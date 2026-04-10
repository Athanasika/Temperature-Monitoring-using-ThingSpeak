#include<lpc21xx.h>
#include<stdio.h>
#include<string.h>
#include "header.h"
#include "lcd.h"
#include "uart.h"

#define BUZ 1<<10
typedef float f32;

void send_to_thingspeak(float temp);
char wait_for_prompt(void);

int main(){
    f32 temp;
    char s[10];

    LCD_INIT();
    UART_CONFIG();

    IODIR0 |= BUZ;
    IOSET0 |= BUZ;

    LCD_CMD(0X80);
    LCD_STRING("INDUSTRIAL AUTOMATION");
    LCD_STRING("WITH IOT");
    delay(1000);

    LCD_CMD(0X01);
    LCD_CMD(0X80);
    LCD_STRING("V25CE3A5");
    delay(1000);

    LCD_CMD(0X01);

    spi_init();

    UART_STRING("AT\r\n");
    delay(3000);

    UART_STRING("ATE0\r\n");
    delay(3000);

    UART_STRING("AT+CWMODE=1\r\n");
    delay(3000);

    UART_STRING("AT+CWJAP=\"Athana\",\"Athana123\"\r\n");
    delay(12000);

    UART_STRING("AT+CIPMUX=0\r\n");
    delay(3000);

    UART_STRING("AT+CIPMODE=0\r\n");
    delay(3000);

    while(1){
        temp = mcp3204_read(0);

        sprintf(s,"%f",temp);

        UART_STRING(s);
        UART_TX('\r');
        UART_TX('\n');

        LCD_CMD(0x80);
        LCD_STRING((unsigned char *)s);

        if(temp > 32){
            IOCLR0 = BUZ;
            delay(500);
            IOSET0 = BUZ;
        }

        send_to_thingspeak(temp);
    }
}

void send_to_thingspeak(float temp){
    char cmd[150];
    char len[10];

    sprintf(cmd,
        "GET /update?api_key=AC9AN9885IF8N4OM&field1=%.2f\r\n",
 
       temp);

    sprintf(len,"%d",strlen(cmd));

    UART_STRING("AT+CIPSTART=\"TCP\",\"184.106.153.149\",80\r\n");
    delay(6000);

    UART_STRING("AT+CIPSEND=");
    UART_STRING(len);
    UART_STRING("\r\n");

    if(wait_for_prompt()){ 
        UART_STRING(cmd);
        delay(15000);
    }

    UART_STRING("AT+CIPCLOSE\r\n");
    delay(3000);
}

char wait_for_prompt(void){
    unsigned int timeout = 0;
    while(timeout < 8000){
        if(U0LSR & 0x01){
            char c = U0RBR;
            if(c == '>') return 1;
        }
        delay(1);
        timeout++;
    }
    return 0;
}