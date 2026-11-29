#include <REGX52.H>

void Delay100us()		//@11.0592MHz
{
	unsigned char i;
	i = 43;
	while (--i);
}

void DelayMS(int ms) {
	// 1ms = 10 * 100us
	ms *= 10;
	while (ms--)
		Delay100us();
}

void main() {
	unsigned char ch = 0;
	while (1) {
		if (!ch) 
			ch = 1;
		else 
			ch = ch << 1;
		
		P1 = ch;
		DelayMS(100);
	}
}