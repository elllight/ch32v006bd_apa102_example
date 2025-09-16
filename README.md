# ch32v006_rgbled — APA102 on CH32V006 (ch32fun)

CH32V006에서 ch32fun(framework-ch32v003fun) 기반으로 APA102/SK9822 LED 스트립을 구동하는 경량 C 드라이버와 예제입니다. 동적 메모리 미사용, 비트뱅 방식, 루프 언롤링으로 속도를 확보했습니다.

## 특징
- C 기반 드라이버(`lib/apa102_fun/`), `malloc` 미사용(사용자 버퍼 제공)
- 바이트 전송 8비트 언롤링으로 빠른 토글
- 지연 매크로 `APA_CLK_DELAY()`로 손쉬운 파형/속도 조절
- 간단한 예제: 2개 LED, 무지개 효과

## 디렉터리
- `src/main.c`: 예제 애플리케이션(무지개)
- `lib/apa102_fun/apa102_fun.h, .c`: APA102 드라이버(C)
- `platformio.ini`: 보드/프레임워크 설정(ch32v003fun)

## 요구사항
- 보드: CH32V006F8P6 등
- 도구: PlatformIO Core(또는 VSCode PIO 확장), 업로더(WCH-Link / On-board / minichlink)

## 하드웨어 연결(기본)
- DATA: `PC3`
- CLK: `PC4`
- GND: 보드와 공통 접지
- VCC: 스트립 전원(사양에 맞게 5V 또는 3.3V, 로직 레벨 호환 확인)

필요시 `src/main.c` 상단을 수정하세요:
```c
#define DATA_PIN PC3
#define CLK_PIN  PC4
#define LED_COUNT 2
```

## 빌드/업로드
### VSCode PlatformIO
- Project Tasks → `genericCH32V006F8P6` → Build / Upload

### CLI
```powershell
py -m pip install --user platformio
py -m platformio run                # 빌드
py -m platformio run -t upload      # 업로드(업로더 연결 필수)
```

## 드라이버 API 요약
헤더: `lib/apa102_fun/apa102_fun.h`
```c
typedef struct {
	uint16_t led_count;
	uint8_t *colors_bgr; // 길이 = led_count * 3, B,G,R 순서
	uint8_t brightness;  // 0..31
	uint32_t data_pin;
	uint32_t clock_pin;
} apa102_fun_t;

void apa102_fun_init(apa102_fun_t *ctx, uint16_t led_count, uint32_t data_pin, uint32_t clock_pin, uint8_t *colors_buf);
void apa102_fun_set_brightness(apa102_fun_t *ctx, uint8_t brightness);
void apa102_fun_set_pixel(apa102_fun_t *ctx, uint16_t index, uint8_t r, uint8_t g, uint8_t b);
void apa102_fun_clear(apa102_fun_t *ctx);
void apa102_fun_show(apa102_fun_t *ctx);
```

- 색 버퍼는 애플리케이션이 제공하는 정적 배열을 사용합니다.
- 내부 저장 순서는 B,G,R 입니다.

## 예제(무지개 효과)
`src/main.c`의 핵심 흐름:
```c
static uint8_t g_led_colors[LED_COUNT * 3];
static apa102_fun_t g_strip;

apa102_fun_init(&g_strip, LED_COUNT, DATA_PIN, CLK_PIN, g_led_colors);
apa102_fun_set_brightness(&g_strip, 5);
apa102_fun_clear(&g_strip);
apa102_fun_show(&g_strip);

static void hsv_to_rgb(uint16_t h, uint8_t s, uint8_t v, uint8_t *pr, uint8_t *pg, uint8_t *pb) { /* 구현 참고 */ }

uint8_t t8 = 0;
while (1) {
	for (uint16_t i = 0; i < LED_COUNT; i++) {
		uint8_t p = (uint8_t)(t8 - (uint8_t)(i * 8));
		uint16_t h = (uint16_t)((uint32_t)p * 359u / 256u);
		uint8_t r=0,g=0,b=0; hsv_to_rgb(h, 255, 255, &r, &g, &b);
		apa102_fun_set_pixel(&g_strip, i, r, g, b);
	}
	apa102_fun_show(&g_strip);
	Delay_Ms(1);
	t8++;
}
```

## 성능/타이밍 조절
- 전송 지연: `lib/apa102_fun/apa102_fun.c` 상단
```c
#ifndef APA_CLK_DELAY
#define APA_CLK_DELAY() // { __NOP(); }
#endif
```
- 필요시 `platformio.ini`에서 오버라이드:
```ini
build_flags = -DAPA_CLK_DELAY()={__NOP();__NOP();}
```
- 바이트 전송은 8비트 언롤링되어 있습니다.

## 라이선스
- 본 드라이버/예제: MIT

이슈/기여 환영합니다.
