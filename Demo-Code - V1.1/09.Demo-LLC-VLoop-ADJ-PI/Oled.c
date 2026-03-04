/****************************************************************************************
  *
  * @author  文七电源设计
  * @淘宝店铺链接：https://shop227154945.taobao.com
  * @file : OLED.c
  * @brief: OLED显示屏幕程序
  * @version V1.0
  * @date 08-02-2021
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
  * @Copyright著作权文七电源所有
  * @attention
  *
  ******************************************************************************
  */
#include "DSP28x_Project.h"
#include "OLED.h"
#include "ISR1.h"
#include "SCIcom.h"
#include "oledfont.h"

//计时器，在5毫秒的中断中计时
int OledCnt=0;
/** ===================================================================
**     Funtion Name :void OLEDShow(void)
**     Description : OLED显示函数
**     显示模块
**     显示状态：IDEL,RISISING,RUNNING,ERROR
**     显示输出电压：两位小数
**     显示输出电流：两位小数
**     Parameters  :
**     Returns     :
** ===================================================================*/
void OLEDShow(void)
{
    unsigned char Vtemp[4]={0,0,0,0};
    unsigned char Itemp[4]={0,0,0,0};
    unsigned long VoutT=0,IoutT=0;
    static unsigned char SMFlagTemp=10;

    //将采样值转换成实际值，并扩大100倍(显示屏幕带小数点)
    VoutT = SADC.VAvg*7130>>15;
    IoutT = SADC.IAvg*2201>>15;

    if(DF.SMFlag==0)
    {
        VoutT=0;
        IoutT=0;
    }
    //输出电压 //分别保存实际电压和电流的每一位，小数点后两位保留
    Vtemp[0] = (unsigned char)(VoutT/1000);
    Vtemp[1] = (unsigned char)((VoutT-(unsigned char)Vtemp[0]*1000)/100);
    Vtemp[2] = (unsigned char)((VoutT-(unsigned int)Vtemp[0]*1000-(unsigned int)Vtemp[1]*100)/10);
    Vtemp[3] = (unsigned char)(VoutT-(unsigned int)Vtemp[0]*1000-(unsigned int)Vtemp[1]*100-(unsigned int)Vtemp[2]*10);
    //输出电流
    Itemp[0] = (unsigned char)(IoutT/1000);
    Itemp[1] = (unsigned char)((IoutT-(unsigned char)Itemp[0]*1000)/100);
    Itemp[2] = (unsigned char)((IoutT-(unsigned int)Itemp[0]*1000-(unsigned int)Itemp[1]*100)/10);
    Itemp[3] = (unsigned char)(IoutT-(unsigned int)Itemp[0]*1000-(unsigned int)Itemp[1]*100-(unsigned int)Itemp[2]*10);
    //参考电压

    if(SMFlagTemp!= DF.SMFlag) //电源工作状态有变换，更新屏幕
    {
        SMFlagTemp = DF.SMFlag;
        //显示电源工作状态
        switch(DF.SMFlag)
        {
            case  Init : OLED_ShowStr(55,2,"Init    ",2); break; //初始化
            case  Wait : OLED_ShowStr(55,2,"Waiting",2); break; //等待状态
            case  Rise : OLED_ShowStr(55,2,"Rising  ",2); break;   //软启动状态
            case  Run : OLED_ShowStr(55,2,"Running  ",2); break;//运行状态
            case  Err : //故障状态
            {
                if(getRegBits(DF.ErrFlag,F_SW_OVP))
                    OLED_ShowStr(55,2,"Err:OVP ",2);
                if(getRegBits(DF.ErrFlag,F_SW_OCP))
                    OLED_ShowStr(55,2,"Err:OCP ",2);
                if(getRegBits(DF.ErrFlag,F_LLC_OCP))
                    OLED_ShowStr(55,2,"Err:LOCP",2);
                if(getRegBits(DF.ErrFlag,F_SW_SHORT))
                    OLED_ShowStr(55,2,"Err:Short",2);
                if(getRegBits(DF.ErrFlag,F_SW_UVP))
                    OLED_ShowStr(55,2,"Err:UVP ",2);
                if(getRegBits(DF.ErrFlag,F_CAN_LOST))
                    OLED_ShowStr(55,2,"Err:CANL",2);
                if(getRegBits(DF.ErrFlag,F_SW_OTP))
                    OLED_ShowStr(55,2,"Err:OTP ",2);
                break;
            }
        }
    }
    //显示电压电流每一位
    OLEDShowData(50,4,Vtemp[0]);
    OLEDShowData(60,4,Vtemp[1]);
    OLEDShowData(75,4,Vtemp[2]);
    OLEDShowData(85,4,Vtemp[3]);
    OLEDShowData(50,6,Itemp[0]);
    OLEDShowData(60,6,Itemp[1]);
    OLEDShowData(75,6,Itemp[2]);
    OLEDShowData(85,6,Itemp[3]);
}

/*
** ===================================================================
************************************OLED驱动程序************************************
** ===================================================================
*/
//OLDE地址
#define I2C_OLED_ADDR  0x3C
#define CMD 0x00  // 命令
#define DAT  0x40  // 数据
/*
** ===================================================================
**     Funtion Name : void SendI2c_WithStop(unsigned char addr,unsigned char *sndbuf,unsigned char cnt)
**     Description : 发送I2C数据
**     Parameters  :
**     addr: 目标I2C设备地址
**     sndbuf：发送数据
**     cnt：发送字节数量
**     Returns     : none
** ===================================================================
*/
void SendI2c_WithStop(unsigned char addr,unsigned char *sndbuf,unsigned char cnt)
{
    unsigned int i = 0;

    //若发送寄存器中有数据存在，等待3MS后复位发送和接收寄存器
    while(I2caRegs.I2CMDR.bit.STP == 1 || I2caRegs.I2CFFTX.bit.TXFFST != 0)
    {
        //等待100us
        DELAY_US(3);
        if(i >= 1000)
        {
            //清空发送和接收寄存器-reset'
            I2caRegs.I2CMDR.all = 0;
            I2caRegs.I2CFFTX.bit.TXFFRST = 0;
            I2caRegs.I2CFFRX.bit.RXFFRST = 0;
        }
        i++;
    }
    //enable
    I2caRegs.I2CMDR.bit.IRS = 1;
    //Enable
    I2caRegs.I2CFFTX.bit.TXFFRST = 1;
    I2caRegs.I2CFFRX.bit.RXFFRST = 1;

    //从机地址
    I2caRegs.I2CSAR = addr;
    //发送字节数
    I2caRegs.I2CCNT = cnt;
    //开始发送数据
    for(i = 0; i < cnt; i ++)
        I2caRegs.I2CDXR = sndbuf[i];

    //STT STP MST TRX IRS=1 RM=0 8bit
    I2caRegs.I2CMDR.all = 0x6E20;
    //I2caRegs.I2CMDR.all = 0x6620;
}

/*
** ===================================================================
**     Funtion Name : void WriteCmd(unsigned char cmd)
**     Description : 写命令
**     Parameters  :
**     Returns     : none
** ===================================================================
*/
void WriteCmd(unsigned char cmd)
{
    unsigned char buff[2]={0};

    buff[0]  = CMD;
    buff[1] =  cmd;
    SendI2c_WithStop(I2C_OLED_ADDR,buff,2);
    //DELAY_US(100);
}

/*
** ===================================================================
**     Funtion Name : void WriteDat(unsigned char data)
**     Description : 写数据
**     Parameters  :
**     Returns     : none
** ===================================================================
*/
void WriteDat(unsigned char data)
{
    unsigned char buff[2]={0};

    buff[0]  = DAT;
    buff[1] =  data;
    SendI2c_WithStop(I2C_OLED_ADDR,buff,2);
    //DELAY_US(5000);
}
/*
** ===================================================================
**     Funtion Name : OLED_Init(void)
**     Description : OLED初始化
**     Parameters  :
**     Returns     : none
** ===================================================================
*/
void OLED_Init(void)
{
    DELAY_US(200);//这里的延时很重要

    WriteCmd(0xAE); //display off
    WriteCmd(0x20); //Set Memory Addressing Mode
    WriteCmd(0x10); //00,Horizontal Addressing Mode;01,Vertical Addressing Mode;10,Page Addressing Mode (RESET);11,Invalid
    WriteCmd(0xb0); //Set Page Start Address for Page Addressing Mode,0-7
    WriteCmd(0xc8); //Set COM Output Scan Direction
    WriteCmd(0x00); //---set low column address
    WriteCmd(0x10); //---set high column address
    WriteCmd(0x40); //--set start line address
    WriteCmd(0x81); //--set contrast control register
    WriteCmd(0xff); //亮度调节 0x00~0xff
    WriteCmd(0xa1); //--set segment re-map 0 to 127
    WriteCmd(0xa6); //--set normal display
    WriteCmd(0xa8); //--set multiplex ratio(1 to 64)
    WriteCmd(0x3F); //
    WriteCmd(0xa4); //0xa4,Output follows RAM content;0xa5,Output ignores RAM content
    WriteCmd(0xd3); //-set display offset
    WriteCmd(0x00); //-not offset
    WriteCmd(0xd5); //--set display clock divide ratio/oscillator frequency
    WriteCmd(0xf0); //--set divide ratio
    WriteCmd(0xd9); //--set pre-charge period
    WriteCmd(0x22); //
    WriteCmd(0xda); //--set com pins hardware configuration
    WriteCmd(0x12);
    WriteCmd(0xdb); //--set vcomh
    WriteCmd(0x20); //0x20,0.77xVcc
    WriteCmd(0x8d); //--set DC-DC enable
    WriteCmd(0x14); //
    WriteCmd(0xaf); //--turn on oled panel

    DELAY_US(200);
}
/** ===================================================================
**     Funtion Name :void MX_OLED_Init(void)
**     Description :OLED初始化函数
**     通用OLED驱动程序
**     Parameters  :
**     Returns     :
** ===================================================================*/
void MX_OLED_Init(void)
{
    //初始化OLED
    OLED_Init();
    OLED_CLS();
    //显示标题
    OLED_ShowStr(25,0,"PFC-LLC-M",2);
    OLED_ShowStr(0,2,"State:",2);
    OLED_ShowStr(0,4,"Vout:",2);
    OLED_ShowStr(68,4,".",2);
    OLED_ShowStr(95,4,"V",2);
    OLED_ShowStr(0,6,"Iout:",2);
    OLED_ShowStr(68,6,".",2);
    OLED_ShowStr(95,6,"A",2);
    OLED_ON();
}
/*
** ===================================================================
**     Funtion Name : void OLED_SetPos(unsigned char x, unsigned char y)
**     Description : 设置起始点坐标
**     Parameters  :
**     Returns     : none
** ===================================================================
*/
void OLED_SetPos(unsigned char x, unsigned char y)
{
    WriteCmd(0xb0+y);
    WriteCmd(((x&0xf0)>>4)|0x10);
    WriteCmd((x&0x0f)|0x01);
}
/*
** ===================================================================
**     Funtion Name : void OLED_Fill(unsigned char fill_Data)
**     Description : //全屏填充
**     Parameters  :
**     Returns     : none
** ===================================================================
*/
void OLED_Fill(unsigned char fill_Data)
{
    unsigned char m,n;
    for(m=0;m<8;m++)
    {
        WriteCmd(0xb0+m);       //page0-page1
        WriteCmd(0x00);     //low column start address
        WriteCmd(0x10);     //high column start address
        for(n=0;n<128;n++)
        {
            WriteDat(fill_Data);
        }
    }
}
/*
** ===================================================================
**     Funtion Name : void OLED_CLS(void)
**     Description ://清屏
**     Parameters  :
**     Returns     : none
** ===================================================================
*/
void OLED_CLS(void)
{
    OLED_Fill(0x00);
    DELAY_US(100);
}
/*
** ===================================================================
**     Funtion Name :void OLED_ON(void)
**     Description ://点亮
**     Parameters  :
**     Returns     : none
** ===================================================================
*/
void OLED_ON(void)
{
    WriteCmd(0X8D);  //设置电荷泵
    WriteCmd(0X14);  //开启电荷泵
    WriteCmd(0XAF);  //OLED唤醒
}
/*
** ===================================================================
**     Funtion Name :void OLED_OFF(void)
**     Description ://关闭
**     Parameters  :
**     Returns     : none
** ===================================================================
*/
void OLED_OFF(void)
{
    WriteCmd(0X8D);  //设置电荷泵
    WriteCmd(0X10);  //关闭电荷泵
    WriteCmd(0XAE);  //OLED休眠
}
/*
** ===================================================================
**     Funtion Name :void OLED_ShowStr(unsigned char x, unsigned char y, unsigned char ch[], unsigned char TextSize)
// Parameters     : x,y -- 起始点坐标(x:0~127, y:0~7); ch[] -- 要显示的字符串; TextSize -- 字符大小(1:6*8 ; 2:8*16)
// Description    : 显示codetab.h中的ASCII字符,有6*8和8*16可选择
**     Returns     : none
** ===================================================================
*/
void OLED_ShowStr(unsigned char x, unsigned char y, unsigned char ch[], unsigned char TextSize)
{
    unsigned char c = 0,i = 0,j = 0;
    switch(TextSize)
    {
        case 1:
        {
            while(ch[j] != '\0')
            {
                c = ch[j] - 32;
                if(x > 126)
                {
                    x = 0;
                    y++;
                }
                OLED_SetPos(x,y);
                for(i=0;i<6;i++)
                WriteDat(F6x8[c][i]);
                x += 6;
                j++;
            }
        }break;
        case 2:
        {
            while(ch[j] != '\0')
            {
                c = ch[j] - 32;
                if(x > 120)
                {
                    x = 0;
                    y++;
                }
                OLED_SetPos(x,y);
                for(i=0;i<8;i++)
                WriteDat(F8X16[c*16+i]);
                OLED_SetPos(x,y+1);
                for(i=0;i<8;i++)
                WriteDat(F8X16[c*16+i+8]);
                x += 8;
                j++;
            }
        }break;
    }
}
/*
** ===================================================================
**     Funtion Name :void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N)
// Parameters     : x,y -- 起始点坐标(x:0~127, y:0~7); N:汉字在.h中的索引
// Description    : 显示ASCII_8x16.h中的汉字,16*16点阵
**     Returns     : none
** ===================================================================
*/
void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N)
{
    unsigned char wm=0;
    unsigned int  adder=32*N;
    OLED_SetPos(x , y);
    for(wm = 0;wm < 16;wm++)
    {
        WriteDat(F16x16[adder]);
        adder += 1;
    }
    OLED_SetPos(x,y + 1);
    for(wm = 0;wm < 16;wm++)
    {
        WriteDat(F16x16[adder]);
        adder += 1;
    }
}
/*
** ===================================================================
**     Funtion Name :void OLED_DrawBMP(unsigned char x0,unsigned char y0,unsigned char x1,unsigned char y1,unsigned char BMP[])
// Parameters     : x0,y0 -- 起始点坐标(x0:0~127, y0:0~7); x1,y1 -- 起点对角线(结束点)的坐标(x1:1~128,y1:1~8)
// Description    : 显示BMP位图
**     Returns     : none
** ===================================================================
*/
void OLED_DrawBMP(unsigned char x0,unsigned char y0,unsigned char x1,unsigned char y1,unsigned char BMP[])
{
    unsigned int j=0;
    unsigned char x,y;

    if(y1%8==0)
    y = y1/8;
    else
    y = y1/8 + 1;
    for(y=y0;y<y1;y++)
    {
        OLED_SetPos(x0,y);
        for(x=x0;x<x1;x++)
        {
            WriteDat(BMP[j++]);
        }
    }
}
/*
** ===================================================================
**     Funtion Name :void OLED_ShowChar(unsigned char x,unsigned char y,unsigned char chr,unsigned char Char_Size)
**     Description    : 显示字节
**     Parameters     :
**     Returns     : none
** ===================================================================
*/
void OLED_ShowChar(unsigned char x,unsigned char y,unsigned char chr,unsigned char Char_Size)
{
    unsigned char c=0,i=0;
    c=chr-' ';//得到偏移后的值
    if(x>128-1){x=0;y=y+2;}
    if(Char_Size ==16)
    {
        OLED_SetPos(x,y);
        for(i=0;i<8;i++)
        WriteDat(F8X16[c*16+i]);
        OLED_SetPos(x,y+1);
        for(i=0;i<8;i++)
        WriteDat(F8X16[c*16+i+8]);
    }
    else
    {
        OLED_SetPos(x,y);
        for(i=0;i<6;i++)
        WriteDat(F6x8[c][i]);
    }
}

/*
** ===================================================================
**     Funtion Name :unsigned long oled_pow(unsigned char m,unsigned char n)
**     Description    :
**     Parameters     :
**     Returns     : none
** ===================================================================
*/
unsigned long oled_pow(unsigned char m,unsigned char n)
{
    unsigned long result=1;
    while(n--)result*=m;
    return result;
}
/*
** ===================================================================
**     Funtion Name :void OLED_ShowNum(unsigned char x,unsigned char y,unsigned long num,unsigned char len,unsigned char size2)
**     Description    :
**     //显示2个数字
//x,y :起点坐标
//len :数字的位数
//size:字体大小
//mode:模式   0,填充模式;1,叠加模式
//num:数值(0~4294967295);
**     Parameters     :
**     Returns     : none
** ===================================================================
*/
void OLED_ShowNum(unsigned char x,unsigned char y,unsigned long num,unsigned char len,unsigned char size2)
{
    unsigned char t,temp;
    unsigned char enshow=0;
    for(t=0;t<len;t++)
    {
        temp=(num/oled_pow(10,len-t-1))%10;
        if(enshow==0&&t<(len-1))
        {
            if(temp==0)
            {
                OLED_ShowChar(x+(size2/2)*t,y,' ',size2);
                continue;
            }
            else
                enshow=1;
        }
        OLED_ShowChar(x+(size2/2)*t,y,temp+'0',size2);
    }
}
/*
** ===================================================================
**     Funtion Name :void OLEDShowData(unsigned char x,unsigned char y,unsigned char temp)
**     Description    :
**     //以字符串的形式显示数字
//x,y :起点坐标
//temp:数字
**     Parameters     :
**     Returns     : none
** ===================================================================
*/
void OLEDShowData(unsigned char x,unsigned char y,unsigned char temp)
{
    switch(temp)
    {
        case  0: OLED_ShowStr(x,y,"0",2);
        break;
        case  1: OLED_ShowStr(x,y,"1",2);
        break;
        case  2: OLED_ShowStr(x,y,"2",2);
        break;
        case  3: OLED_ShowStr(x,y,"3",2);
        break;
        case  4: OLED_ShowStr(x,y,"4",2);
        break;
        case  5: OLED_ShowStr(x,y,"5",2);
        break;
        case  6: OLED_ShowStr(x,y,"6",2);
        break;
        case  7: OLED_ShowStr(x,y,"7",2);
        break;
        case  8: OLED_ShowStr(x,y,"8",2);
        break;
        case  9: OLED_ShowStr(x,y,"9",2);
        break;
    }
}
