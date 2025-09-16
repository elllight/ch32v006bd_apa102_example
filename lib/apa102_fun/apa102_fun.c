#include "apa102_fun.h"

#ifndef APA_CLK_DELAY
#define APA_CLK_DELAY() //{ __NOP(); }
#endif

static inline void write_byte(apa102_fun_t *ctx, uint8_t value) {
	// Unrolled 8-bit output for speed
	funDigitalWrite(ctx->data_pin, (value >> 7) & 0x01 ? FUN_HIGH : FUN_LOW);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_HIGH);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_LOW);

	funDigitalWrite(ctx->data_pin, (value >> 6) & 0x01 ? FUN_HIGH : FUN_LOW);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_HIGH);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_LOW);

	funDigitalWrite(ctx->data_pin, (value >> 5) & 0x01 ? FUN_HIGH : FUN_LOW);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_HIGH);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_LOW);

	funDigitalWrite(ctx->data_pin, (value >> 4) & 0x01 ? FUN_HIGH : FUN_LOW);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_HIGH);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_LOW);

	funDigitalWrite(ctx->data_pin, (value >> 3) & 0x01 ? FUN_HIGH : FUN_LOW);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_HIGH);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_LOW);

	funDigitalWrite(ctx->data_pin, (value >> 2) & 0x01 ? FUN_HIGH : FUN_LOW);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_HIGH);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_LOW);

	funDigitalWrite(ctx->data_pin, (value >> 1) & 0x01 ? FUN_HIGH : FUN_LOW);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_HIGH);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_LOW);

	funDigitalWrite(ctx->data_pin, (value >> 0) & 0x01 ? FUN_HIGH : FUN_LOW);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_HIGH);
	APA_CLK_DELAY();
	funDigitalWrite(ctx->clock_pin, FUN_LOW);
}

static inline void write_zeros(apa102_fun_t *ctx, uint8_t count_bytes) {
	while (count_bytes--) write_byte(ctx, 0x00);
}

static inline void write_ones(apa102_fun_t *ctx, uint8_t count_bytes) {
	while (count_bytes--) write_byte(ctx, 0xFF);
}

void apa102_fun_init(apa102_fun_t *ctx, uint16_t led_count, uint32_t data_pin, uint32_t clock_pin, uint8_t *colors_buf) {
	ctx->led_count = led_count;
	ctx->data_pin = data_pin;
	ctx->clock_pin = clock_pin;
	ctx->colors_bgr = colors_buf;
	ctx->brightness = 8;
	funPinMode(ctx->data_pin, GPIO_Speed_50MHz | GPIO_CNF_OUT_PP);
	funPinMode(ctx->clock_pin, GPIO_Speed_50MHz | GPIO_CNF_OUT_PP);
	funDigitalWrite(ctx->data_pin, FUN_LOW);
	funDigitalWrite(ctx->clock_pin, FUN_LOW);
}

void apa102_fun_set_brightness(apa102_fun_t *ctx, uint8_t brightness) {
	if (brightness > 31) brightness = 31;
	ctx->brightness = brightness;
}

void apa102_fun_set_pixel(apa102_fun_t *ctx, uint16_t index, uint8_t red, uint8_t green, uint8_t blue) {
	if (!ctx || !ctx->colors_bgr) return;
	if (index >= ctx->led_count) return;
	uint32_t base = (uint32_t)index * 3u;
	ctx->colors_bgr[base + 0] = blue;
	ctx->colors_bgr[base + 1] = green;
	ctx->colors_bgr[base + 2] = red;
}

void apa102_fun_clear(apa102_fun_t *ctx) {
	if (!ctx || !ctx->colors_bgr) return;
	for (uint32_t i = 0; i < (uint32_t)ctx->led_count * 3u; ++i) {
		ctx->colors_bgr[i] = 0;
	}
}

void apa102_fun_show(apa102_fun_t *ctx) {
	if (!ctx || !ctx->colors_bgr) return;
	write_zeros(ctx, 4);
	for (uint16_t i = 0; i < ctx->led_count; ++i) {
		uint8_t hdr = 0xE0 | (ctx->brightness & 0x1F);
		write_byte(ctx, hdr);
		uint32_t base = (uint32_t)i * 3u;
		write_byte(ctx, ctx->colors_bgr[base + 0]); // B
		write_byte(ctx, ctx->colors_bgr[base + 1]); // G
		write_byte(ctx, ctx->colors_bgr[base + 2]); // R
	}
	uint16_t end_bytes = (ctx->led_count + 15) / 16;
	if (end_bytes < 1) end_bytes = 1;
	write_ones(ctx, (uint8_t)end_bytes);
}


