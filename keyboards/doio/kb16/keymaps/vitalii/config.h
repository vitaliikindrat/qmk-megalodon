#pragma once

// 1000 Hz USB polling
#define USB_POLLING_INTERVAL_MS 1
#define DEBOUNCE 5

// The play/FN knob: a tap is play/pause, held is FN
#define TAPPING_TERM 200

// How long the mode knob must be held to leave osu!
#define OSU_EXIT_HOLD_MS 500

// No boot logo: the layer name shows at once
#define OLED_LOGO_TIMEOUT 0
#define OLED_TIMEOUT 60000
#define RGB_MATRIX_TIMEOUT 600000

// The screen is redrawn at most 10 times a second, so I2C never sits in the key scan
#define OLED_UPDATE_INTERVAL 100

// WS2812 data pin A10 = TIM1 channel 3; TIM1's update event is DMA1 channel 5 on F103
#define WS2812_PWM_DRIVER PWMD1
#define WS2812_PWM_CHANNEL 3
#define WS2812_PWM_DMA_STREAM STM32_DMA1_STREAM5
#define WS2812_PWM_DMA_CHANNEL 5
