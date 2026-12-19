#include <REGX52.H>

void SelectDigit(char idx) {
	P2 = ~(0x01 << idx);
}
char numberMap[10] = {
    63, 6, 91, 79, 102, 109, 125, 7, 127, 111
};

void SetNumber(char num, char dot) {
	P1 = 0xff;
	if (dot) {
		P1 &= ~(0x01 << 7);
	}
	
	P1 &= ~(numberMap[num]);
}


void Delay100us() //@12MHz
{
    unsigned char i;

    i = 47;
    while (--i)
        ;
}

void DelayMS(int ms)
{
    // 1ms = 10 * 100us
    ms *= 10;
    while (ms--)
        Delay100us();
}


void main() {
	char num = 0;
	while (1) {
		char i = 4;
		while (i < 8) {
			SelectDigit(i);
			SetNumber(num, 0);
			i++;
		}
		P2 = 0x00;
	  DelayMS(1000);
		
		num = (num + 1) % 10;
	}
	while (1);
}