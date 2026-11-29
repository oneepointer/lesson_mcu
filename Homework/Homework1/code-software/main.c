#include <REGX52.H>
#include <intrins.h>

#define LED_PORT P1

sbit KEY = P3^2;

void Delay100us(void) 		//@12.000MHz
{
	unsigned char i;

	_nop_();
	i = 47;
	while (--i);
}

static void Delay10ms(void)
{
	unsigned char i;

	for (i = 0; i < 100; i++) {
		Delay100us();
	}
}

static void LedSet(unsigned char mask)
{
	LED_PORT = (unsigned char)~mask;
}

static bit Wait1sOrKeyPressed(void)
{
	unsigned char i;

	for (i = 0; i < 100; i++) {
		Delay10ms();
		if (KEY == 0) {
			return 1;
		}
	}
	return 0;
}

static void BlinkWhileKeyPressed(void)
{
	unsigned char i;

	while (KEY == 0) {
		LedSet(0xFF);
		for (i = 0; i < 50; i++) {
			Delay10ms();
			if (KEY != 0) {
				break;
			}
		}
		if (KEY != 0) {
			break;
		}

		LedSet(0x00);
		for (i = 0; i < 50; i++) {
			Delay10ms();
			if (KEY != 0) {
				break;
			}
		}
	}

	LedSet(0x00);
}

void main(void)
{
	unsigned char i;

	LED_PORT = 0xFF;
	KEY = 1;

	while (1) {
		if (KEY == 0) {
			BlinkWhileKeyPressed();
			continue;
		}

		for (i = 0; i < 8; i++) {
			LedSet((unsigned char)(1 << i));
			if (Wait1sOrKeyPressed()) {
				break;
			}
		}
	}
}
