// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "esp_lv_adapter.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

// The round UI assets are built for this geometry. Check it before use.
#define AMOLED_WIDTH 466
#define AMOLED_HEIGHT 466
#define AMOLED_BPP 16

esp_err_t amoled_panel_init(size_t transfer_bytes, esp_lcd_panel_handle_t *panel,
                            esp_lcd_panel_io_handle_t *io);
esp_err_t amoled_register_touch(lv_display_t *display);
esp_err_t amoled_set_brightness(int percent);
int amoled_get_brightness(void);
lv_display_t *amoled_display_start(void);

#ifdef __cplusplus
}
#endif
