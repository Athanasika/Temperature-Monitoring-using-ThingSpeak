#include<lpc21xx.h>

typedef float f32;

typedef unsigned char u8;


f32 mcp3204_read(u8 channel){

u8 lbyte;

u8 hbyte;


f32 adc_val;

f32 temp_val;



IOCLR0=1<<7;   //select cs active low //IOCLR0=1<<7

spi0(0x06);



hbyte=spi0(channel<<6);
lbyte=spi0(0x00);


IOSET0=1<<7;     //deselect cs active low //IOSET0=1<<7


adc_val=((hbyte&0x0f)<<8)|lbyte;

temp_val=((adc_val*3.3)/4096)*100;


return temp_val;

}
