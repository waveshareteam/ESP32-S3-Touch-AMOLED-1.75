#include <stdio.h>
#include <cstring>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_check.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "sdkconfig.h"
#include "esp_board_periph.h"
#include "esp_board_device.h"
#include "gen_board_device_custom.h"

#define TAG "main"

// PMU interrupt and I2C config
#define PMU_INPUT_PIN (gpio_num_t) CONFIG_PMU_INTERRUPT_PIN
#define PMU_INPUT_PIN_SEL (1ULL << PMU_INPUT_PIN)

#define I2C_MASTER_TIMEOUT_MS 1000

static i2c_master_bus_handle_t i2c_bus_handle = NULL;
static i2c_master_dev_handle_t pmu_dev_handle = NULL;
static QueueHandle_t gpio_evt_queue = NULL;

// Function declarations
extern esp_err_t pmu_init();
extern void pmu_isr_handler();

// ISR for GPIO
static void IRAM_ATTR pmu_irq_handler(void *arg) {
    uint32_t gpio_num = (uint32_t)arg;
    xQueueSendFromISR(gpio_evt_queue, &gpio_num, NULL);
}

// Keep the XPowers probe and rail sequence. The board's automatic power
// initializer would program the charge profile before PMU.begin().
esp_err_t i2c_init() {
    void *cfg = nullptr;
    ESP_RETURN_ON_ERROR(esp_board_device_get_config("axp2101_power_manager", &cfg), TAG, "PMU config");
    auto *pmu = static_cast<const dev_custom_axp2101_power_manager_config_t *>(cfg);
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config(pmu->peripheral_name, &cfg), TAG, "I2C config");

    // This standalone example uses port 0, unlike the GUI projects on port 1.
    auto bus = *static_cast<const i2c_master_bus_config_t *>(cfg);
    bus.i2c_port = static_cast<i2c_port_num_t>(CONFIG_I2C_MASTER_PORT_NUM);
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config(pmu->peripheral_name, &bus, sizeof(bus)),
                        TAG, "Select I2C port");
    void *handle = nullptr;
    ESP_RETURN_ON_ERROR(esp_board_periph_ref_handle(pmu->peripheral_name, &handle), TAG, "Start I2C");
    i2c_bus_handle = static_cast<i2c_master_bus_handle_t>(handle);
    i2c_device_config_t device = {};
    device.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    device.device_address = pmu->i2c_addr;
    device.scl_speed_hz = pmu->frequency;
    return i2c_master_bus_add_device(i2c_bus_handle, &device, &pmu_dev_handle);
}

// PMU read function using new API
int pmu_register_read(uint8_t devAddr, uint8_t regAddr, uint8_t *data, uint8_t len) {
    esp_err_t ret = i2c_master_transmit_receive(pmu_dev_handle, &regAddr, 1, data, len, I2C_MASTER_TIMEOUT_MS);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "PMU READ FAILED!");
        return -1;
    }
    return 0;
}

// PMU write function using new API
int pmu_register_write_byte(uint8_t devAddr, uint8_t regAddr, uint8_t *data, uint8_t len) {
    uint8_t *buffer = (uint8_t *)malloc(len + 1);
    if (!buffer) return -1;
    buffer[0] = regAddr;
    memcpy(&buffer[1], data, len);

    esp_err_t ret = i2c_master_transmit(pmu_dev_handle, buffer, len + 1, I2C_MASTER_TIMEOUT_MS);
    free(buffer);

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "PMU WRITE FAILED!");
        return -1;
    }
    return 0;
}

// PMU event task
static void pmu_hander_task(void *args) {
    while (1) {
        pmu_isr_handler();
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

extern "C" void app_main(void) {
    // gpio_evt_queue = xQueueCreate(5, sizeof(uint32_t));
    // irq_init();

    ESP_ERROR_CHECK(i2c_init());
    ESP_LOGI(TAG, "I2C initialized successfully");

    ESP_ERROR_CHECK(pmu_init());

    xTaskCreate(pmu_hander_task, "App/pwr", 4 * 1024, NULL, 10, NULL);
}
