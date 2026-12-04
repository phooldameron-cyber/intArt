#ifndef BOARD_CONFIG_H_
#define BOARD_CONFIG_H_

#include <driver/gpio.h>

// ============================================================
//  ESP32-S3 N16R8 (2x USB-C) + INMP441 + PCM5102 + OLED + boton
// ============================================================

// Audio
#define AUDIO_INPUT_REFERENCE true
#define AUDIO_INPUT_SAMPLE_RATE 16000
#define AUDIO_OUTPUT_SAMPLE_RATE 24000

// Dos buses I2S separados (microfono = RX, DAC = TX)
#define AUDIO_I2S_METHOD_SIMPLEX

// Altavoz / DAC PCM5102 (TX)
#define AUDIO_I2S_SPK_GPIO_BCLK GPIO_NUM_15   // PCM5102 BCK
#define AUDIO_I2S_SPK_GPIO_LRCK GPIO_NUM_16   // PCM5102 LCK
#define AUDIO_I2S_SPK_GPIO_DOUT GPIO_NUM_17   // PCM5102 DIN

// Microfono INMP441 (RX)
#define AUDIO_I2S_MIC_GPIO_SCK GPIO_NUM_4     // INMP441 SCK
#define AUDIO_I2S_MIC_GPIO_WS  GPIO_NUM_5     // INMP441 WS
#define AUDIO_I2S_MIC_GPIO_DIN GPIO_NUM_6     // INMP441 SD

// OLED I2C
#define DISPLAY_SDA_PIN GPIO_NUM_8
#define DISPLAY_SCL_PIN GPIO_NUM_9
#define DISPLAY_WIDTH 128

#if CONFIG_OLED_SSD1306_128X32
#define DISPLAY_HEIGHT 32
#elif CONFIG_OLED_SSD1306_128X64
#define DISPLAY_HEIGHT 64
#elif CONFIG_OLED_SH1106_128X64
#define DISPLAY_HEIGHT 64
#define SH1106
#else
#error "OLED screen type not selected"
#endif

#define DISPLAY_MIRROR_X true
#define DISPLAY_MIRROR_Y true

// Boton de hablar (pulsador a GND, pull-up interno)
#define TALK_BUTTON_GPIO GPIO_NUM_10
// Boton BOOT de la placa (GPIO0), solo para uso interno
#define BOOT_BUTTON_GPIO GPIO_NUM_0

// Sin LED propio: GPIO_NUM_NC desactiva el LED
#define BUILTIN_LED_GPIO GPIO_NUM_NC

#endif  // BOARD_CONFIG_H_
