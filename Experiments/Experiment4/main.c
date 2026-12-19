#include <reg52.h>

sbit KEY = P2 ^ 0;

#define T0_RELOAD_H 0x4C
#define T0_RELOAD_L 0x00

static unsigned char tick = 0;
static bit running = 0;
static char count = 0;

void timer0_init(void)
{
	TMOD &= 0xF0;
	TMOD |= 0x01;
	TH0 = T0_RELOAD_H;
	TL0 = T0_RELOAD_L;
	ET0 = 1;
	EA = 1;
}

void timer0_isr(void) interrupt 1
{
	TH0 = T0_RELOAD_H;
	TL0 = T0_RELOAD_L;
	if (++tick >= 10)
	{
		tick = 0;
		P1 = ~P1;
	}
}

void delay_ms(unsigned int ms)
{
	unsigned int i, j;
	for (i = 0; i < ms; i++)
		for (j = 0; j < 110; j++)
			;
}

void toggle_state()
{
	if (!running)
	{
		running = 1;
		tick = 0;
		P1 = 0x00;
		TH0 = T0_RELOAD_H;
		TL0 = T0_RELOAD_L;
		TR0 = 1;
	}
	else
	{
		running = 0;
		TR0 = 0;
		P1 = 0xFF;
	}
}

bit clicked = 0;

void main(void)
{
	P1 = 0xFF;
	timer0_init();

	while (1)
	{
		if (KEY == 0)
		{
			delay_ms(10);
			if (KEY == 0 && !clicked)
			{
				clicked = 1;
				count++;
				if (count >= 4) toggle_state();
			}
		}
		else
		{
			delay_ms(10);
			if (KEY == 1 && clicked)
			{
				clicked = 0;
			}
		}
	}
}