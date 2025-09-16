// ch32fun + APA102 example: 2 LEDs cycle colors every 200ms
#include "ch32fun.h"
#include <stdint.h>
#include <apa102_fun.h>

#define DATA_PIN PC3  // user-set
#define CLK_PIN  PC4
#define LED_COUNT 2
static uint8_t g_led_colors[LED_COUNT * 3];
static apa102_fun_t g_strip;

// HSV(0..359, 0..255, 0..255) -> RGB(0..255)
static void hsv_to_rgb(uint16_t h, uint8_t s, uint8_t v, uint8_t *pr, uint8_t *pg, uint8_t *pb)
{
	uint8_t f = (uint8_t)((h % 60u) * 255u / 60u);
	uint8_t p = (uint8_t)((255u - s) * (uint16_t)v / 255u);
	uint8_t q = (uint8_t)((255u - (uint16_t)f * s / 255u) * (uint16_t)v / 255u);
	uint8_t t = (uint8_t)((255u - (255u - f) * (uint16_t)s / 255u) * (uint16_t)v / 255u);
	uint8_t r = 0, g = 0, b = 0;
	switch ((h / 60u) % 6u) {
		case 0: r = v; g = t; b = p; break;
		case 1: r = q; g = v; b = p; break;
		case 2: r = p; g = v; b = t; break;
		case 3: r = p; g = q; b = v; break;
		case 4: r = t; g = p; b = v; break;
		default: r = v; g = p; b = q; break;
	}
	*pr = r; *pg = g; *pb = b;
}

int main()
{
	SystemInit();
	funGpioInitAll();

	apa102_fun_init(&g_strip, LED_COUNT, DATA_PIN, CLK_PIN, g_led_colors);
	apa102_fun_set_brightness(&g_strip, 5);
	apa102_fun_clear(&g_strip);
	apa102_fun_show(&g_strip);

	uint8_t t8 = 0; // time/16ms tick approx
	while(1)
	{
		for (uint16_t i = 0; i < LED_COUNT; i++)
		{
			uint8_t p = (uint8_t)(t8 - (uint8_t)(i * 8));
			uint16_t h = (uint16_t)((uint32_t)p * 359u / 256u);
			uint8_t r=0, g=0, b=0;
			hsv_to_rgb(h, 255, 255, &r, &g, &b);
			apa102_fun_set_pixel(&g_strip, i, r, g, b);
		}
		apa102_fun_show(&g_strip);
		Delay_Ms(1);
		t8++;
	}
}
