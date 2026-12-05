#include <p33FJ32MC202.h>
#include "config.h"
#include "display.h"
#include <stdint.h>

// =====================
// TM1637 en RB8 (CLK) y RB9 (DIO)
// =====================
#define TM1637_CLK         LATBbits.LATB8
#define TM1637_DIO         LATBbits.LATB9
#define TM1637_CLK_DIR     TRISBbits.TRISB8
#define TM1637_DIO_DIR     TRISBbits.TRISB9
#define TM1637_DIO_READ    PORTBbits.RB9


void TM1637_Start(void) {
    TM1637_DIO_DIR = 0;  
    TM1637_CLK_DIR = 0;  
    TM1637_DIO = 1;
    TM1637_CLK = 1;
    TM1637_DIO = 0;
    TM1637_CLK = 0;
}

void TM1637_Stop(void) {
    TM1637_DIO_DIR = 0;
    TM1637_CLK = 0;
    TM1637_DIO = 0;
    TM1637_CLK = 1;
    TM1637_DIO = 1; 
}

unsigned char TM1637_WriteByte(unsigned char b) {
    unsigned char i;
    for (i = 0; i < 8; i++) {
        TM1637_CLK = 0;
        TM1637_DIO = (b & 0x01);
        b >>= 1;
        TM1637_CLK = 1;
    }
    
    TM1637_CLK = 0;
    TM1637_DIO_DIR = 1;   // leer ACK
    TM1637_CLK = 1;
    unsigned char ack = (TM1637_DIO_READ == 0) ? 1 : 0;
    TM1637_CLK = 0;
    TM1637_DIO_DIR = 0;
    return ack;
}


void TM1637_DisplayNumber(unsigned int num) {
    unsigned char d1, d2, d3, d4;
    const unsigned char digitToSegment[10] = { 0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

    d1 = (num / 1000) % 10;
    d2 = (num / 100) % 10;
    d3 = (num / 10) % 10;
    d4 = num % 10;

    TM1637_Start();
    TM1637_WriteByte(0x40);
    TM1637_Stop();

    TM1637_Start();
    TM1637_WriteByte(0xC0);
    TM1637_WriteByte(digitToSegment[d1]);
    TM1637_WriteByte(digitToSegment[d2]);
    TM1637_WriteByte(digitToSegment[d3]);
    TM1637_WriteByte(digitToSegment[d4]);
    TM1637_Stop();

    TM1637_Start();
    TM1637_WriteByte(0x88 + 7);
    TM1637_Stop();
}




