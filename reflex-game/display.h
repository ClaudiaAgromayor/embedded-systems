
#ifndef DISPLAY_H
#define	DISPLAY_H

void TM1637_Start(void);
void TM1637_Stop(void);
unsigned char TM1637_WriteByte(unsigned char b);
void TM1637_DisplayNumber(unsigned int num);


#endif







