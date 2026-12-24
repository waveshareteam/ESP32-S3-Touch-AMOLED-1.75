// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "driver/gpio.h"
#include "esp_codec_dev.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    AMOLED_AUDIO_SPECTRUM,
    AMOLED_AUDIO_FACTORY,
} amoled_audio_profile_t;

esp_err_t amoled_audio_init(amoled_audio_profile_t profile, esp_codec_dev_handle_t *play,
                            esp_codec_dev_handle_t *record);
void amoled_audio_deinit(void);
gpio_num_t amoled_audio_pa_pin(void);

#ifdef __cplusplus
}
#endif
