#include <stdio.h>
#include <stdint.h>
#include "driver/gptimer.h"
#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED_PIN GPIO_NUM_18
#define DUTY_MAX 1000
#define DUTY_ADIM 20
#define ALARM_SAYISI 10000

volatile uint8_t bayrak = 0;

static bool IRAM_ATTR timer_isr(gptimer_handle_t timer, const gptimer_alarm_event_data_t *veri, void *arg) {
    bayrak = 1;       // bayrağı kaldır
    return false;
}

void app_main(void) {
    ledc_timer_config_t pwm_timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = 5000,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ledc_timer_config(&pwm_timer);

    ledc_channel_config_t pwm_kanal = {
        .gpio_num = LED_PIN,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0,
    };
    ledc_channel_config(&pwm_kanal);

    gptimer_handle_t zamanlayici = NULL;

    gptimer_config_t zamanlayici_ayar = {
        .clk_src = GPTIMER_CLK_SRC_DEFAULT,
        .direction = GPTIMER_COUNT_UP,
        .resolution_hz = 1000000,         // 1 sayım = 1 µs
    };
    gptimer_new_timer(&zamanlayici_ayar, &zamanlayici);

    gptimer_event_callbacks_t olaylar = {
        .on_alarm = timer_isr,
    };
    gptimer_register_event_callbacks(zamanlayici, &olaylar, NULL);

    gptimer_alarm_config_t alarm_ayar = {
        .alarm_count = ALARM_SAYISI,       // 10000 µs = 10 ms
        .reload_count = 0,
        .flags.auto_reload_on_alarm = true,
    };
    gptimer_set_alarm_action(zamanlayici, &alarm_ayar);

    gptimer_enable(zamanlayici);
    gptimer_start(zamanlayici);

    int duty = 0;
    int yon = 1;

    while (1) {
        if (bayrak == 1) {
            bayrak = 0;
            duty = duty + yon * DUTY_ADIM;

            if (duty >= DUTY_MAX) {      // tepeye geldik
                yon = -1;
            }
            if (duty <= 0) {      // dibe geldik
                yon = 1;
            }

            ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, duty);
            ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
        }

        vTaskDelay(1);
    }
}
