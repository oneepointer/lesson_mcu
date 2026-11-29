#include <REGX52.H>

#define LED_PORT P1

sbit KEY = P3^2;

volatile unsigned char led_index;
volatile unsigned int run_ms;
volatile unsigned int blink_ms;
volatile unsigned char blink_mode;
volatile unsigned char blink_state;

static void LedSet(unsigned char mask)
{
	LED_PORT = (unsigned char)~mask;
}

static void Timer0_Init(void)
{
	TMOD &= 0xF0;
	TMOD |= 0x01;
	TH0 = 0xFC;
	TL0 = 0x18;        /* 1 ms @ 12 MHz */
	TF0 = 0;
	ET0 = 1;
	TR0 = 1;
}

static void Int0_Init(void)
{
	IT0 = 1;
	IE0 = 0;
	EX0 = 1;
	EA = 1;
}

void Timer0_ISR(void) interrupt 1
{
	TH0 = 0xFC;
	TL0 = 0x18;

	if (blink_mode != 0) {
		if (++blink_ms >= 500) {
			blink_ms = 0;
			blink_state = (unsigned char)!blink_state;
			LedSet(blink_state ? 0xFF : 0x00);
		}
	} else {
		if (++run_ms >= 1000) {
			run_ms = 0;
			led_index++;
			led_index &= 0x07;
			LedSet((unsigned char)(1 << led_index));
		}
	}
}

void Int0_ISR(void) interrupt 0
{
	blink_mode = 1;
	blink_ms = 0;
	blink_state = 1;
	run_ms = 0;
	LedSet(0xFF);
}

void main(void)
{
	LED_PORT = 0xFF;
	KEY = 1;
	blink_mode = 0;
	blink_state = 0;
	led_index = 0;
	run_ms = 0;
	blink_ms = 0;
	LedSet(0x01);

	Timer0_Init();
	Int0_Init();

	while (1) {
		if ((blink_mode != 0) && (KEY != 0)) {
			EA = 0;
			blink_mode = 0;
			blink_state = 0;
			blink_ms = 0;
			run_ms = 0;
			led_index = 0;
			LedSet(0x01);
			EA = 1;
		}
	}
}
