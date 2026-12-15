#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_log.h"

static const char *TAG = "FAULT_NODE";

#define FAULT_LED_GPIO      GPIO_NUM_4
#define FAULT_BTN_GPIO      GPIO_NUM_5
#define DEBOUNCE_US         50000LL   // 50 ms debounce window in microseconds

static volatile uint32_t g_fault_count = 0;
static volatile bool g_fault_triggered = false;
static volatile int64_t g_last_isr_time_us = 0;

static void IRAM_ATTR fault_gpio_isr_handler(void *arg)
{
    int64_t now_us = esp_timer_get_time();

    if ((now_us - g_last_isr_time_us) > DEBOUNCE_US) {
        g_fault_count++;
        g_fault_triggered = true;
        g_last_isr_time_us = now_us;
        gpio_set_level(FAULT_LED_GPIO, 1);
    }
}

static void hardware_gpio_init(void)
{
    gpio_config_t led_conf = {
        .pin_bit_mask = (1ULL << FAULT_LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&led_conf));

    gpio_config_t btn_conf = {
        .pin_bit_mask = (1ULL << FAULT_BTN_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE
    };
    ESP_ERROR_CHECK(gpio_config(&btn_conf));

    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(FAULT_BTN_GPIO, fault_gpio_isr_handler, NULL));
}

void app_main(void)
{
    hardware_gpio_init();
    ESP_LOGI(TAG, "ISR Fault Monitor initialized on GPIO %d", FAULT_BTN_GPIO);

    while (1) {
        if (g_fault_triggered) {
            g_fault_triggered = false;
            ESP_LOGW(TAG, "Hardware Interrupt Caught! Total Faults: %lu",
                     (unsigned long)g_fault_count);

            vTaskDelay(pdMS_TO_TICKS(500));
            gpio_set_level(FAULT_LED_GPIO, 0);
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
