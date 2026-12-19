#include <stdio.h>
#include <stdint.h>
#include "driver/gpio.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED1_PIN GPIO_NUM_16
#define LED2_PIN GPIO_NUM_17
#define LED3_PIN GPIO_NUM_18
#define LED4_PIN GPIO_NUM_19

#define BUTON_PIN GPIO_NUM_0

#define ADIM_SURESI 200000

int64_t son_basis = 0;
volatile uint8_t bayrak = 0;


typedef enum { KAPALI, TEK, KAYAN, HEPSI_YANIP_SONER } mod_t;

const gpio_num_t ledler[4] = { LED1_PIN, LED2_PIN, LED3_PIN, LED4_PIN };

static void IRAM_ATTR buton_isr(void *arg) {

    int64_t simdi = esp_timer_get_time();
    if (simdi - son_basis >= 30000) {
    son_basis = simdi;
    bayrak = 1;
}
}

void app_main(void) {
    gpio_config_t led_ayar = {
        .pin_bit_mask = (1ULL << LED1_PIN) | (1ULL << LED2_PIN) | (1ULL << LED3_PIN) | (1ULL << LED4_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE, 
    };
    gpio_config(&led_ayar);

    gpio_config_t buton_ayar = {
        .pin_bit_mask = (1ULL << BUTON_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
    };
    gpio_config(&buton_ayar);

    gpio_install_isr_service(0);
    gpio_isr_handler_add(BUTON_PIN, buton_isr, NULL);

    mod_t mod = KAPALI;

    int64_t son_adim = 0;
    int aktif_led = 0;
    int hepsi_durum = 0;

    while (1) {
        if (bayrak == 1) {
            bayrak = 0;

            switch (mod) {
                case KAPALI:            mod = TEK;               break;
                case TEK:               mod = KAYAN;             break;
                case KAYAN:             mod = HEPSI_YANIP_SONER; break;
                case HEPSI_YANIP_SONER: mod = KAPALI;            break;
            }

            printf("Mod: %d\n", mod);
        }

        switch (mod) {
            case KAPALI:
                for (int i = 0; i < 4; i++) {
                    gpio_set_level(ledler[i], 0);
                }
                break;

            case TEK:
                for (int i = 0; i < 4; i++) {
                    gpio_set_level(ledler[i], 0);
                }
                gpio_set_level(ledler[0], 1);
                break;

            case KAYAN: {
                int64_t simdi = esp_timer_get_time();
                if (simdi - son_adim >= ADIM_SURESI) {
                    son_adim = simdi;

                    for (int i = 0; i < 4; i++) {
                        gpio_set_level(ledler[i], 0);
                    }
                    gpio_set_level(ledler[aktif_led], 1);

                    aktif_led = (aktif_led + 1) % 4;
                }
                break;
            }

            case HEPSI_YANIP_SONER: {
                int64_t simdi = esp_timer_get_time();
                if (simdi - son_adim >= ADIM_SURESI) {
                    son_adim = simdi;

                    hepsi_durum = !hepsi_durum;

                    for (int i = 0; i < 4; i++) {
                        gpio_set_level(ledler[i], hepsi_durum);
                    }
                }
                break;
            }
        }

        vTaskDelay(1);
    }
}



