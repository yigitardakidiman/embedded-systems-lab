#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_PIN GPIO_NUM_18
#define BUTON_PIN GPIO_NUM_0


void app_main(void) {
    gpio_config_t led_ayar = {
        .pin_bit_mask = (1ULL << LED_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&led_ayar);

    gpio_config_t buton_ayar = {
        .pin_bit_mask = (1ULL << BUTON_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&buton_ayar);

    int onceki_basis = 1;

    int led_durum = 0;

    while(1){

        int buton = gpio_get_level(BUTON_PIN);
        
        if (onceki_basis == 1 && buton == 0){
            led_durum = !led_durum;
            gpio_set_level(LED_PIN, led_durum);
        }

        onceki_basis = buton;
        vTaskDelay(10);
    }
}





