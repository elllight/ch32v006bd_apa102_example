#pragma once

#include "ch32fun.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	uint16_t led_count;
	uint8_t *colors_bgr; // length = led_count * 3, order: B,G,R per LED
	uint8_t brightness;  // 0..31
	uint32_t data_pin;
	uint32_t clock_pin;
} apa102_fun_t;

void apa102_fun_init(apa102_fun_t *ctx, uint16_t led_count, uint32_t data_pin, uint32_t clock_pin, uint8_t *colors_buf);
void apa102_fun_set_brightness(apa102_fun_t *ctx, uint8_t brightness);
void apa102_fun_set_pixel(apa102_fun_t *ctx, uint16_t index, uint8_t red, uint8_t green, uint8_t blue);
void apa102_fun_clear(apa102_fun_t *ctx);
void apa102_fun_show(apa102_fun_t *ctx);

#ifdef __cplusplus
}
#endif


