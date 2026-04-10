#include<lpc21xx.h>
typedef unsigned char u8;
void UART_CONFIG(void);
void UART_TX(u8 txbyte);
u8 UART_RX(void);
void UART_STRING(char *);

void UART_CONFIG(){
PINSEL0|=0x5;
U0LCR=0x83;
U0DLL=97;
U0DLM=0;
U0LCR=0x03;
}
void UART_TX(u8 txbyte){
U0THR=txbyte;
while(((U0LSR>>5)&1)==0);
}
u8 UART_RX(){
while((U0LSR&1)==0);
return U0RBR;
}

void UART_STRING(char *p){
while(*p){
UART_TX(*p++);
}
}
