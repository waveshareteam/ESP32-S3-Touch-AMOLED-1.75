idf_component_register(SRCS "amoled_display.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_lvgl_adapter esp_lcd lvgl
    PRIV_REQUIRES esp_board_manager)
