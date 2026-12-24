// SPDX-License-Identifier: Apache-2.0
#include "amoled_display.h"
#include "esp_board_device.h"
#include "esp_board_periph.h"
#include "esp_check.h"
#include "dev_display_lcd.h"
#include "dev_lcd_touch.h"
#include "periph_spi.h"

static const char *TAG = "amoled";
static esp_lcd_panel_io_handle_t panel_io;
static uint8_t brightness;

esp_err_t amoled_panel_init(size_t transfer_bytes, esp_lcd_panel_handle_t *panel,
                            esp_lcd_panel_io_handle_t *io)
{
    void *config = NULL;
    ESP_RETURN_ON_ERROR(esp_board_device_get_config("display_lcd", &config), TAG, "Panel config");
    const dev_display_lcd_config_t *lcd = config;
    ESP_RETURN_ON_FALSE(lcd->lcd_width == AMOLED_WIDTH && lcd->lcd_height == AMOLED_HEIGHT &&
                        lcd->bits_per_pixel == AMOLED_BPP, ESP_ERR_INVALID_SIZE, TAG, "Unexpected geometry");

    // Factory uses a short DMA transfer. Other projects use the board default.
    if (transfer_bytes) {
        const char *bus = lcd->sub_cfg.spi.spi_name;
        ESP_RETURN_ON_ERROR(esp_board_periph_get_config(bus, &config), TAG, "Display bus config");
        periph_spi_config_t spi = *(const periph_spi_config_t *)config;
        spi.spi_bus_config.max_transfer_sz = transfer_bytes;
        ESP_RETURN_ON_ERROR(esp_board_periph_override_config(bus, &spi, sizeof(spi)), TAG, "DMA limit");
    }
    ESP_RETURN_ON_ERROR(esp_board_device_init("display_lcd"), TAG, "Initialize panel");
    void *handle = NULL;
    ESP_RETURN_ON_ERROR(esp_board_device_get_handle("display_lcd", &handle), TAG, "Panel handle");
    const dev_display_lcd_handles_t *lcd_handles = handle;
    *panel = lcd_handles->panel_handle;
    *io = panel_io = lcd_handles->io_handle;
    return ESP_OK;
}

esp_err_t amoled_register_touch(lv_display_t *display)
{
    void *handle = NULL;
    ESP_RETURN_ON_ERROR(esp_board_device_init("lcd_touch"), TAG, "Initialize touch");
    ESP_RETURN_ON_ERROR(esp_board_device_get_handle("lcd_touch", &handle), TAG, "Touch handle");
    const dev_lcd_touch_handles_t *touch = handle;
    const esp_lv_adapter_touch_config_t config =
        ESP_LV_ADAPTER_TOUCH_DEFAULT_CONFIG(display, touch->touch_handle);
    return esp_lv_adapter_register_touch(&config) ? ESP_OK : ESP_FAIL;
}

esp_err_t amoled_set_brightness(int percent)
{
    if (!panel_io) {
        return ESP_ERR_INVALID_STATE;
    }
    if (percent < 0 || percent > 100) {
        return ESP_ERR_INVALID_ARG;
    }
    const uint8_t value = percent * 255 / 100;
    // CO5300 QSPI write command, display brightness register 0x51.
    ESP_RETURN_ON_ERROR(esp_lcd_panel_io_tx_param(panel_io, 0x02005100, &value, 1), TAG, "Brightness");
    brightness = value;
    return ESP_OK;
}

int amoled_get_brightness(void)
{
    return panel_io ? brightness * 100 / 255 : -1;
}

static void align_area(lv_event_t *event)
{
    lv_area_t *area = lv_event_get_param(event);
    area->x1 &= ~1;
    area->y1 &= ~1;
    area->x2 |= 1;
    area->y2 |= 1;
}

lv_display_t *amoled_display_start(void)
{
    esp_lv_adapter_config_t adapter = ESP_LV_ADAPTER_DEFAULT_CONFIG();
    if (esp_lv_adapter_init(&adapter) != ESP_OK) {
        return NULL;
    }
    esp_lcd_panel_handle_t panel;
    esp_lcd_panel_io_handle_t io;
    if (amoled_panel_init(0, &panel, &io) != ESP_OK) {
        return NULL;
    }
    const esp_lv_adapter_display_config_t config = {
        .panel = panel,
        .panel_io = io,
        .profile = {
            .interface = ESP_LV_ADAPTER_PANEL_IF_OTHER,
            .rotation = ESP_LV_ADAPTER_ROTATE_0,
            .hor_res = AMOLED_WIDTH,
            .ver_res = AMOLED_HEIGHT,
            .buffer_height = 50,
            .use_psram = true,
            .require_double_buffer = true,
        },
        .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_NONE,
    };
    lv_display_t *display = esp_lv_adapter_register_display(&config);
    if (!display) {
        return NULL;
    }
    lv_display_add_event_cb(display, align_area, LV_EVENT_INVALIDATE_AREA, NULL);
    if (amoled_register_touch(display) != ESP_OK || amoled_set_brightness(100) != ESP_OK ||
        esp_lv_adapter_start() != ESP_OK) {
        return NULL;
    }
    return display;
}
