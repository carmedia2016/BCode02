/*
 * OLED.h
 *
 *  Created on: 2021Äê8ÔÂ5ÈÕ
 *      Author: chenge-bjb06
 */

#ifndef OLED_H_
#define OLED_H_

extern int OledCnt;

void OLEDShow(void);
void SendI2c_WithStop(unsigned char addr,unsigned char *sndbuf,unsigned char cnt);
void WriteCmd(unsigned char cmd);
void WriteDat(unsigned char data);
void OLED_Init(void);
void MX_OLED_Init(void);
void OLED_SetPos(unsigned char x, unsigned char y) ;
void OLED_Fill(unsigned char fill_Data);
void OLED_CLS(void);
void OLED_ON(void);
void OLED_OFF(void);
void OLED_ShowStr(unsigned char x, unsigned char y, unsigned char ch[], unsigned char TextSize);
void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N);
void OLED_DrawBMP(unsigned char x0,unsigned char y0,unsigned char x1,unsigned char y1,unsigned char BMP[]);
void OLED_ShowChar(unsigned char x,unsigned char y,unsigned char chr,unsigned char Char_Size);
unsigned long oled_pow(unsigned char m,unsigned char n);
void OLED_ShowNum(unsigned char x,unsigned char y,unsigned long num,unsigned char len,unsigned char size2);
void OLEDShowData(unsigned char x,unsigned char y,unsigned char temp);

#endif /* OLED_H_ */
