#include<lpc21xx.h>

void spi_init(){
	PINSEL0|=0x1500;
	S0SPCR=0X38;
	S0SPCCR=150;
	IODIR0|=1<<7;
	IOSET0|=1<<7;
}

unsigned char spi0(unsigned char data){
	unsigned char temp;
	temp=S0SPSR;
	S0SPDR=data;
	while(((S0SPSR>>7)&1)==0);
	return S0SPDR;
}
