idf_component_register(
    SRCS "storage_service.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_board_manager esp_driver_sdmmc fatfs esp_hw_support esp_timer
)
