#include <string.h>
#include <sys/stat.h>
#include "audio_log.h"
#include "audio_mp3.h"

static const char *TAG = "mp3";

static uint32_t read_be32(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] << 24 | (uint32_t)bytes[1] << 16 |
           (uint32_t)bytes[2] << 8 | bytes[3];
}

/* Xing and Info start after the Layer III side information in the first frame. */
static uint64_t mp3_duration_us(const uint8_t *frame, size_t size, uint64_t file_bytes,
                                unsigned rate)
{
    if (size < 4 || file_bytes < size || !rate) return 0;

    const unsigned version = (frame[1] >> 3) & 3;
    if (frame[0] != 0xff || (frame[1] & 0xe6) != 0xe2 || version == 1) return 0;

    const bool mpeg1 = version == 3;
    const bool mono = (frame[3] & 0xc0) == 0xc0;
    const size_t side_info = mpeg1 ? (mono ? 17 : 32) : (mono ? 9 : 17);
    const size_t offset = 4 + ((frame[1] & 1) ? 0 : 2) + side_info;
    if (size < offset + 12) return 0;
    const uint8_t *tag = frame + offset;
    if ((memcmp(tag, "Xing", 4) && memcmp(tag, "Info", 4))) return 0;

    const uint32_t flags = read_be32(tag + 4);
    if (!(flags & 1) || (flags & ~15U)) return 0;
    const size_t tag_size = 12 + ((flags & 2) ? 4 : 0) +
                            ((flags & 4) ? 100 : 0) + ((flags & 8) ? 4 : 0);
    if (size < offset + tag_size) return 0;

    const uint32_t frames = read_be32(tag + 8);
    const unsigned min_frame_bytes = (mpeg1 ? 144 * 32000 : 72 * 8000) / rate;
    const uint64_t tagged_bytes = (flags & 2) ? read_be32(tag + 12) : file_bytes;
    if (!frames || !min_frame_bytes || tagged_bytes > file_bytes || tagged_bytes < size ||
        frames > (tagged_bytes - size) / min_frame_bytes) return 0;

    /* The Xing count describes the following audio frames. */
    return (uint64_t)frames * (mpeg1 ? 1152 : 576) * 1000000 / rate;
}

/* Probe only the initial input buffer. The decoder keeps its own sync search. */
static uint64_t initial_mp3_duration_us(const uint8_t *data, size_t size, FILE *fp)
{
    size_t offset = 0;
    if (size >= 10 && memcmp(data, "ID3", 3) == 0) {
        for (size_t i = 6; i < 10; ++i) {
            if (data[i] & 0x80) return 0;
            offset = (offset << 7) | data[i];
        }
        offset += 10 + ((data[3] == 4 && (data[5] & 0x10)) ? 10 : 0);
    }
    if (offset > size || size - offset < 4) return 0;

    const uint8_t *frame = data + offset;
    const unsigned version = (frame[1] >> 3) & 3;
    const unsigned bitrate_index = frame[2] >> 4;
    const unsigned rate_index = (frame[2] >> 2) & 3;
    if (frame[0] != 0xff || (frame[1] & 0xe6) != 0xe2 || version == 1 ||
        bitrate_index == 0 || bitrate_index == 15 || rate_index == 3) return 0;

    static const unsigned rates[] = {44100, 48000, 32000};
    static const uint16_t bitrates[2][14] = {
        {8, 16, 24, 32, 40, 48, 56, 64, 80, 96, 112, 128, 144, 160},
        {32, 40, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320},
    };
    const bool mpeg1 = version == 3;
    const unsigned rate = rates[rate_index] / (mpeg1 ? 1 : (version == 2 ? 2 : 4));
    const unsigned bitrate = bitrates[mpeg1][bitrate_index - 1];
    const size_t frame_size = (mpeg1 ? 144000 : 72000) * bitrate / rate + ((frame[2] >> 1) & 1);
    if (size - offset < frame_size) return 0;

    struct stat file_stat;
    if (fstat(fileno(fp), &file_stat) != 0 || file_stat.st_size < 0 ||
        (uint64_t)file_stat.st_size < offset) return 0;

    return mp3_duration_us(frame, frame_size, file_stat.st_size - offset, rate);
}

bool is_mp3(FILE *fp) {
    bool is_mp3_file = false;

    fseek(fp, 0, SEEK_SET);

    // see https://en.wikipedia.org/wiki/List_of_file_signatures
    uint8_t magic[3];
    if(sizeof(magic) == fread(magic, 1, sizeof(magic), fp)) {
        if((magic[0] == 0xFF) &&
            (magic[1] == 0xFB))
        {
            is_mp3_file = true;
        } else if((magic[0] == 0xFF) &&
                  (magic[1] == 0xF3))
        {
            is_mp3_file = true;
        } else if((magic[0] == 0xFF) &&
                  (magic[1] == 0xF2))
        {
            is_mp3_file = true;
        } else if((magic[0] == 0x49) &&
                  (magic[1] == 0x44) &&
                  (magic[2] == 0x33)) /* 'ID3' */
        {
            fseek(fp, 0, SEEK_SET);

            /* Get ID3 head */
            mp3_id3_header_v2_t tag;
            if (sizeof(mp3_id3_header_v2_t) == fread(&tag, 1, sizeof(mp3_id3_header_v2_t), fp)) {
                if (memcmp("ID3", (const void *) &tag, sizeof(tag.header)) == 0) {
                    is_mp3_file = true;
                }
            }
        }
    }

    // seek back to the start of the file to avoid
    // missing frames upon decode
    fseek(fp, 0, SEEK_SET);

    return is_mp3_file;
}

/**
 * @return true if data remains, false on error or end of file
 */
DECODE_STATUS decode_mp3(HMP3Decoder mp3_decoder, FILE *fp, decode_data *pData, mp3_instance *pInstance,
                         uint64_t *duration_us) {
    MP3FrameInfo frame_info;

    size_t unread_bytes = pInstance->bytes_in_data_buf - (pInstance->read_ptr - pInstance->data_buf);

    /* somewhat arbitrary trigger to refill buffer - should always be enough for a full frame */
    if (unread_bytes < 1.25 * MAINBUF_SIZE && !pInstance->eof_reached) {
        uint8_t *write_ptr = pInstance->data_buf + unread_bytes;
        size_t free_space = pInstance->data_buf_size - unread_bytes;

        /* move last, small chunk from end of buffer to start,
           then fill with new data */
        memmove(pInstance->data_buf, pInstance->read_ptr, unread_bytes);

        size_t nRead = fread(write_ptr, 1, free_space, fp);

        pInstance->bytes_in_data_buf = unread_bytes + nRead;
        pInstance->read_ptr = pInstance->data_buf;

        if (ferror(fp)) return DECODE_STATUS_ERROR;

        if (feof(fp)) {
            pInstance->eof_reached = true;
        }

        LOGI_2("pos %ld, nRead %d, eof %d", ftell(fp), nRead, pInstance->eof_reached);

        unread_bytes = pInstance->bytes_in_data_buf;
    }

    LOGI_3("data_buf 0x%p, read 0x%p", pInstance->data_buf, pInstance->read_ptr);

    if(unread_bytes == 0) {
        LOGI_1("unread_bytes == 0, status done");
        return DECODE_STATUS_DONE;
    }

    /* ID3v1 is a fixed-size footer. Do not decode sync-like bytes in it. */
    if (pInstance->eof_reached && unread_bytes >= sizeof(mp3_id3_header_v1_t) &&
        memcmp(pInstance->read_ptr + unread_bytes - sizeof(mp3_id3_header_v1_t), "TAG", 3) == 0) {
        unread_bytes -= sizeof(mp3_id3_header_v1_t);
        pInstance->bytes_in_data_buf -= sizeof(mp3_id3_header_v1_t);
        if (unread_bytes == 0) return DECODE_STATUS_DONE;
    }

    if (duration_us && pInstance->first_frame) {
        pInstance->first_frame = false;
        *duration_us = initial_mp3_duration_us(pInstance->read_ptr, unread_bytes, fp);
    }

    /* Find MP3 sync word from read buffer */
    int offset = MP3FindSyncWord(pInstance->read_ptr, unread_bytes);

    LOGI_2("unread %d, total %d, offset 0x%x(%d)",
            unread_bytes, pInstance->bytes_in_data_buf, offset, offset);

    if (offset >= 0) {
        COMPILE_3(int starting_unread_bytes = unread_bytes);
        uint8_t *read_ptr = pInstance->read_ptr + offset; /*!< Data start point */
        unread_bytes -= offset;
        LOGI_3("read 0x%p, unread %d", read_ptr, unread_bytes);
        int mp3_dec_err = MP3Decode(mp3_decoder, &read_ptr, (int*)&unread_bytes, reinterpret_cast<int16_t *>(pData->samples),
0);

        pInstance->read_ptr = read_ptr;

        if(mp3_dec_err == ERR_MP3_NONE) {
            /* Get MP3 frame info */
            MP3GetLastFrameInfo(mp3_decoder, &frame_info);

            pData->fmt.sample_rate = frame_info.samprate;
            pData->fmt.bits_per_sample = frame_info.bitsPerSample;
            pData->fmt.channels = frame_info.nChans;

            pData->frame_count = (frame_info.outputSamps / frame_info.nChans);

            LOGI_3("mp3: channels %d, sr %d, bps %d, frame_count %d, processed %d",
                pData->fmt.channels,
                pData->fmt.sample_rate,
                pData->fmt.bits_per_sample,
                frame_info.outputSamps,
                starting_unread_bytes - unread_bytes);
        } else {
            if (pInstance->eof_reached) {
                ESP_LOGE(TAG, "status error %d, but EOF", mp3_dec_err);
                return DECODE_STATUS_ERROR;
            } else if (mp3_dec_err == ERR_MP3_MAINDATA_UNDERFLOW) {
                // underflow indicates MP3Decode should be called again
                LOGI_1("underflow read ptr is 0x%p", read_ptr);
                return DECODE_STATUS_NO_DATA_CONTINUE;
            } else {
                // NOTE: some mp3 files result in misdetection of mp3 frame headers
                // and during decode these misdetected frames cannot be
                // decoded
                //
                // Rather than give up on the file by returning
                // DECODE_STATUS_ERROR, we ask the caller
                // to continue to call us, by returning DECODE_STATUS_NO_DATA_CONTINUE.
                //
                // The invalid frame data is skipped over as a search for the next frame
                // on the subsequent call to this function will start searching
                // AFTER the misdetected frmame header, dropping the invalid data.
                //
                // We may want to consider a more sophisticated approach here at a later time.
                ESP_LOGE(TAG, "status error %d", mp3_dec_err);
                return DECODE_STATUS_NO_DATA_CONTINUE;
            }
        }
    } else {
        // if we are dropping data there were no frames decoded
        pData->frame_count = 0;

        // drop an even count of words
        size_t words_to_drop = unread_bytes / BYTES_IN_WORD;
        size_t bytes_to_drop = words_to_drop * BYTES_IN_WORD;

        // if the unread bytes is less than BYTES_IN_WORD, we should drop any unread bytes
        // to avoid the situation where the file could have a few extra bytes at the end
        // of the file that isn't at least BYTES_IN_WORD and decoding would get stuck
        if(unread_bytes < BYTES_IN_WORD) {
            bytes_to_drop = unread_bytes;
        }

        // shift the read_ptr to drop the bytes in the buffer
        pInstance->read_ptr += bytes_to_drop;

        /* Sync word not found in frame. Drop data that was read until a word boundary */
        ESP_LOGE(TAG, "MP3 sync word not found, dropping %d bytes", bytes_to_drop);
    }

    return DECODE_STATUS_CONTINUE;
}
