#include<lpc21xx.h>

#define RS 1<<8

#define EN 1<<9

#define LCD 0xf<<14


void LCD_CMD(unsigned char);

void LCD_DATA(unsigned char);

void LCD_INIT(void);

void LCD_STRING(unsigned char *);

void LCD_FLOAT(float);

void LCD_INTEGER(int);

void delay(int ms){

T0PR=15000-1;

T0TCR=0x01;

while(T0TC<ms);

T0TCR=0x03;

T0TCR=0x00;

}


void LCD_INIT(){

IODIR0|=RS|EN|LCD;

LCD_CMD(0x01);

LCD_CMD(0x02);

LCD_CMD(0x0c);

LCD_CMD(0x28);

}


void LCD_CMD(unsigned char cmd){

IOCLR0=LCD;

IOSET0=(0xf0&cmd)<<10;

IOCLR0=RS;

IOSET0=EN;

delay(2);

IOCLR0=EN;


IOCLR0=LCD;

IOSET0=(0x0f&cmd)<<14;

IOCLR0=RS;

IOSET0=EN;

delay(2);

IOCLR0=EN;

}


void LCD_DATA(unsigned char data){

IOCLR0=LCD;

IOSET0=(0xf0&data)<<10;

IOSET0=RS;

IOSET0=EN;

delay(2);

IOCLR0=EN;


IOCLR0=LCD;

IOSET0=(0x0f&data)<<14;

IOSET0=RS;

IOSET0=EN;

delay(2);

IOCLR0=EN;

}


void LCD_STRING(unsigned char *p){

while(*p){

LCD_DATA(*p++);

}

}


void LCD_INTEGER(int n){

unsigned a[5];

signed char i=0;

if(n==0)

LCD_DATA('0');

else
{ 
if (n<0)
{

LCD_DATA('-');

n=-n;
}
while(n!=0)
{

a[i++]=n%10;

n=n/10;
}
}


for(i=i-1;i>=0;i--){

LCD_DATA(a[i]+48);

}

}




void LCD_FLOAT(float f){
char s[20];
sprintf(s,"%f",f);

}




