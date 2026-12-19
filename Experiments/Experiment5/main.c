#include <reg52.h>

unsigned char tick = 0;
bit send_flag = 0;

void uart_init(void)
{
    SCON = 0x50;
    PCON &= 0x7F;
    TMOD &= 0x0F;
    TMOD |= 0x20;
    TH1 = 0xFD;
    TL1 = 0xFD;
    TR1 = 1;
}

void timer0_init(void)
{
    TMOD &= 0xF0;
    TMOD |= 0x01;
    TH0 = 0x4C;
    TL0 = 0x00;
    ET0 = 1;
    EA  = 1;
    TR0 = 1;
}

void timer0_isr(void) interrupt 1
{
    TH0 = 0x4C;
    TL0 = 0x00;
    if (++tick >= 20)
    {
        tick = 0;
        send_flag = 1;
    }
}

void uart_send_byte(unsigned char dat)
{
    SBUF = dat;
    while (!TI);
    TI = 0;
}

void main(void)
{
    unsigned char cnt = 0;

    uart_init();
    timer0_init();

    while (1)
    {
        if (send_flag)
        {
            send_flag = 0;
            uart_send_byte(cnt);
            cnt++;
        }
    }
}