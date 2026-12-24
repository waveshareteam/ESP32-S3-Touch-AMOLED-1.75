# Board Manager exports esp_codec_dev when the selected board enables audio.
idf_component_register(SRCS "amoled_audio.c" INCLUDE_DIRS "include"
    REQUIRES esp_board_manager esp_driver_gpio
    PRIV_REQUIRES esp_driver_i2s)
