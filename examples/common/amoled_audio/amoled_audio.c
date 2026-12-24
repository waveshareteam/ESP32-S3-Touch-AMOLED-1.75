// SPDX-License-Identifier: Apache-2.0
#include "amoled_audio.h"
#include "esp_board_device.h"
#include "esp_board_periph.h"
#include "dev_audio_codec.h"
#include "periph_i2s.h"
#include "esp_codec_dev_defaults.h"
#include "esp_check.h"

static const char *TAG = "amoled_audio";

// The applications switch sample rates and own one duplex data interface.
// Keep the original channel allocation, enable order and failure cleanup.
typedef struct {
    esp_codec_dev_handle_t device;
    const audio_codec_if_t *codec;
    const audio_codec_ctrl_if_t *control;
    const audio_codec_gpio_if_t *gpio;
} codec_t;

static codec_t speaker, microphone;
static i2s_chan_handle_t tx, rx;
static const audio_codec_data_if_t *data_if;
static gpio_num_t pa_pin = GPIO_NUM_NC;

gpio_num_t amoled_audio_pa_pin(void)
{
    return pa_pin;
}

static void release_codec(codec_t *codec)
{
    if (codec->device) {
        esp_codec_dev_close(codec->device);
        esp_codec_dev_delete(codec->device);
    }
    if (codec->codec) {
        audio_codec_delete_codec_if(codec->codec);
    }
    if (codec->control) {
        audio_codec_delete_ctrl_if(codec->control);
    }
    if (codec->gpio) {
        audio_codec_delete_gpio_if(codec->gpio);
    }
    *codec = (codec_t){0};
}

void amoled_audio_deinit(void)
{
    release_codec(&microphone);
    release_codec(&speaker);
    if (data_if) {
        audio_codec_delete_data_if(data_if);
        data_if = NULL;
    }
    if (rx) {
        i2s_channel_disable(rx);
        i2s_del_channel(rx);
        rx = NULL;
    }
    if (tx) {
        i2s_channel_disable(tx);
        i2s_del_channel(tx);
        tx = NULL;
    }
    pa_pin = GPIO_NUM_NC;
}

static esp_err_t start_duplex(const dev_audio_codec_config_t *dac,
                              const dev_audio_codec_config_t *adc, bool factory)
{
    void *cfg = NULL;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config(dac->i2s_cfg.name, &cfg), TAG, "I2S TX config");
    const periph_i2s_config_t *out = cfg;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config(adc->i2s_cfg.name, &cfg), TAG, "I2S RX config");
    const periph_i2s_config_t *in = cfg;
    ESP_RETURN_ON_FALSE(out->port == in->port && out->mode == I2S_COMM_MODE_STD &&
                        in->mode == I2S_COMM_MODE_TDM, ESP_ERR_INVALID_STATE, TAG, "I2S profile");

    i2s_chan_config_t channels = I2S_CHANNEL_DEFAULT_CONFIG(out->port, out->role);
    channels.auto_clear = true;
    ESP_RETURN_ON_ERROR(i2s_new_channel(&channels, &tx, &rx), TAG, "Duplex I2S");
    if (factory) {
        ESP_RETURN_ON_ERROR(i2s_channel_init_std_mode(tx, &out->i2s_cfg.std), TAG, "STD TX");
        ESP_RETURN_ON_ERROR(i2s_channel_init_tdm_mode(rx, &in->i2s_cfg.tdm), TAG, "TDM RX");
        ESP_RETURN_ON_ERROR(i2s_channel_enable(tx), TAG, "Enable TX");
    } else {
        // 05 starts with 22.05 kHz mono STD on both channels. The application
        // then opens the codecs for its 16 kHz stereo FFT capture.
        i2s_std_config_t std = out->i2s_cfg.std;
        std.clk_cfg = (i2s_std_clk_config_t)I2S_STD_CLK_DEFAULT_CONFIG(22050);
        std.slot_cfg = (i2s_std_slot_config_t)I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(
            I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO);
        std.gpio_cfg.din = in->i2s_cfg.tdm.gpio_cfg.din;
        ESP_RETURN_ON_ERROR(i2s_channel_init_std_mode(tx, &std), TAG, "STD TX");
        ESP_RETURN_ON_ERROR(i2s_channel_enable(tx), TAG, "Enable TX");
        ESP_RETURN_ON_ERROR(i2s_channel_init_std_mode(rx, &std), TAG, "STD RX");
    }
    ESP_RETURN_ON_ERROR(i2s_channel_enable(rx), TAG, "Enable RX");
    audio_codec_i2s_cfg_t bus = {.port = out->port, .tx_handle = tx, .rx_handle = rx};
    data_if = audio_codec_new_i2s_data(&bus);
    return data_if ? ESP_OK : ESP_ERR_NO_MEM;
}

static esp_err_t open_codec(codec_t *codec, const dev_audio_codec_config_t *cfg, bool factory)
{
    // Touch has already acquired the shared bus for the display lifetime.
    audio_codec_i2c_cfg_t ctrl = {
        .addr = cfg->i2c_cfg.address,
        .clock_speed_hz = cfg->i2c_cfg.frequency,
    };
    ESP_RETURN_ON_ERROR(esp_board_periph_get_handle(cfg->i2c_cfg.name, &ctrl.bus_handle), TAG, "I2C");
    if (cfg->dac_enabled) {
        codec->gpio = audio_codec_new_gpio();
        ESP_RETURN_ON_FALSE(codec->gpio, ESP_ERR_NO_MEM, TAG, "Codec GPIO");
    }
    codec->control = audio_codec_new_i2c_ctrl(&ctrl);
    ESP_RETURN_ON_FALSE(codec->control, ESP_ERR_NO_MEM, TAG, "Codec control");
    audio_codec_cfg_t hw = {
        .ctrl_if = codec->control,
        .gpio_if = codec->gpio,
        .sys_cfg = cfg->codec_sys_cfg,
        .adc_cfg = cfg->codec_adc_cfg,
        .dac_cfg = cfg->codec_dac_cfg,
        .pa_cfg = cfg->codec_pa_cfg,
        .reset_cfg = cfg->codec_reset_cfg,
        .int_cfg = cfg->codec_int_cfg,
    };
    if (cfg->dac_enabled) {
        pa_pin = hw.pa_cfg.pa_pin;
        hw.pa_cfg.hw_gain.pa_voltage = factory ? 3.3f : 5.0f;
        hw.pa_cfg.hw_gain.codec_dac_voltage = 3.3f;
    } else if (!factory) {
        // esp_codec_dev 1.x selected MIC1 and MIC2 for the default mask.
        hw.adc_cfg.label = "FL,FR,NA,NA";
    }
    codec->codec = audio_codec_new(cfg->chip, &hw, sizeof(hw));
    ESP_RETURN_ON_FALSE(codec->codec, ESP_FAIL, TAG, "Create %s", cfg->chip);
    esp_codec_dev_cfg_t device = {
        .dev_type = cfg->dac_enabled ? ESP_CODEC_DEV_TYPE_OUT : ESP_CODEC_DEV_TYPE_IN,
        .codec_if = codec->codec,
        .data_if = data_if,
    };
    codec->device = esp_codec_dev_new(&device);
    return codec->device ? ESP_OK : ESP_FAIL;
}

esp_err_t amoled_audio_init(amoled_audio_profile_t profile, esp_codec_dev_handle_t *play,
                            esp_codec_dev_handle_t *record)
{
    ESP_RETURN_ON_FALSE(play && record, ESP_ERR_INVALID_ARG, TAG, "Missing output handles");
    ESP_RETURN_ON_FALSE(!data_if, ESP_ERR_INVALID_STATE, TAG, "Audio already active");
    const bool factory = profile == AMOLED_AUDIO_FACTORY;
    void *dac = NULL, *adc = NULL;
    ESP_RETURN_ON_ERROR(esp_board_device_get_config("audio_dac", &dac), TAG, "DAC");
    ESP_RETURN_ON_ERROR(esp_board_device_get_config("audio_adc", &adc), TAG, "ADC");
    esp_err_t ret;
    ESP_GOTO_ON_ERROR(start_duplex(dac, adc, factory), fail, TAG, "Start clocks");
    ESP_GOTO_ON_ERROR(open_codec(&speaker, dac, factory), fail, TAG, "Speaker");
    ESP_GOTO_ON_ERROR(open_codec(&microphone, adc, factory), fail, TAG, "Microphones");
    *play = speaker.device;
    *record = microphone.device;
    return ESP_OK;
fail:
    amoled_audio_deinit();
    return ret;
}
