/****************************************************************************************
  *
  * @author  文七电源设计
  * @淘宝店铺链接：https://shop227154945.taobao.com
  * @file : main.c
  * @brief: 主函数，初始化函数相关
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

//******************函数声明*********************//
//系统时钟初始化函数声明
void SysCtrlInit(void);
//OLED使用I2C功能初始化
void I2CA_Init(void);

extern Uint16 RamfuncsLoadStart;
extern Uint16 RamfuncsLoadSize;
extern Uint16 RamfuncsRunStart;

void main(void)
{
    DINT;//关闭所有中断

    SysCtrlInit(); //初始化时钟
    InitPieCtrl();//复位中断向量
    InitPieVectTable();//初始化中断向量表
    
    //将程序复制至RAM内存中运行-此程序可以不需要
    memcpy((Uint16 *)&RamfuncsRunStart,(Uint16 *)&RamfuncsLoadStart,(unsigned long)&RamfuncsLoadSize);
    //调用初始化Flash
    InitFlash();
    //IC2初始化
    I2CA_Init();
   //延时5mS后
    DELAY_US(5000);
    //初始化显示屏
    MX_OLED_Init();

    for(;;)
    {
        //延时500mS后
         DELAY_US(500000);
        OLEDShow();//刷新屏幕显示
    }
}

/************************************初始化函数*******************************/

/*****************************************************************************
 *  函    数:void SysCtrlInit(void)
 *  功    能:系统时钟初始化
 *  配置内容：
 *
 *  矫正时钟信号（必须先使能ADC时钟信号）
 *  禁用时钟输出功能
 *  系统时钟配置如下：
 *  系统时钟1使用内部时钟1
 *  系统时钟2使用外部时钟（实际不起作用）
 *  看门狗使用内部时钟1
 *  CUP定时器2使用内部时钟1
 *  CPU定时器2不分频
 *  使能内容部晶振1（时钟1）
 *  暂停时，时钟1信号暂停（默认）
 *  关闭内部晶振2（时钟2）
 *  暂停时，时钟2信号暂停（默认）
 *  暂停时，看门狗时钟信号暂停（默认）
 *  禁止外部时钟输入功能
 *  禁止外部晶振功能
 *  时钟丢失时，立即无延时复位（默认）
 *
 * PLL设置如下：
 * 确认系统时钟正常，系统时钟丢失将停止PLL设置；
 *  确保PLL分频为0，如果非0，将其写0；
 *  关闭丢失时钟检测 PLL切换时防止检测到系统时钟报错
 *  9分频，设置时钟频率，CLKIN*6=60Mhz   CLKIN = 10Mhz;
 *  一直等待，直到PLL时钟锁存；
 *  丢失时钟检测开启；
 *  最终系统时钟： CLKIN*6/1 = 60Mhz;SYSCLKOUT=60Mhz
 *
*****************************************************************************/
void SysCtrlInit(void)
{
    EALLOW;
    //使能ADC时钟
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 1;
    //时钟矫正函数，在这之前要使能ADC时钟
    (*Device_cal)();
    //关闭ADC时钟
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 0;

    // 禁用外部时钟功能
    SysCtrlRegs.XCLK.bit.XCLKOUTDIV = 3;

    //时钟控制寄存器配置
    //系统时钟1使用内部时钟1
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRCSEL = 0;
    //系统时钟2使用外部时钟（实际不起作用）
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRC2SEL = 0;
    //看门狗使用内部时钟1
    SysCtrlRegs.CLKCTL.bit.WDCLKSRCSEL = 0;
    //CUP定时器2使用内部时钟1
    SysCtrlRegs.CLKCTL.bit.TMR2CLKSRCSEL = 2;
    // CPU定时器2不分频
    SysCtrlRegs.CLKCTL.bit.TMR2CLKPRESCALE = 0;
    //使能内容部晶振1（时钟1）
    SysCtrlRegs.CLKCTL.bit.INTOSC1OFF = 0;
    //暂停时，时钟1信号暂停（默认）
    SysCtrlRegs.CLKCTL.bit.INTOSC1HALTI = 0;
    //关闭内部晶振2（时钟2）
    SysCtrlRegs.CLKCTL.bit.INTOSC2OFF = 1;
    //暂停时，时钟2信号暂停（默认）
    SysCtrlRegs.CLKCTL.bit.INTOSC2HALTI = 0;
    //暂停时，看门狗时钟信号暂停（默认）
    SysCtrlRegs.CLKCTL.bit.WDHALTI = 0;
    //禁止外部时钟输入功能
    SysCtrlRegs.CLKCTL.bit.XCLKINOFF = 1;
    //禁止外部晶振功能
    SysCtrlRegs.CLKCTL.bit.XTALOSCOFF = 1;
    //时钟丢失时，立即无延时复位（默认）
    SysCtrlRegs.CLKCTL.bit.NMIRESETSEL = 0;

    // PLL设置
    // 先将PLL分频寄存器清0，关闭系统时钟检测，修改PLL倍频寄存器，等待PLL时钟锁存；

    //确认系统时钟正常，系统时钟丢失将停止PLL设置；
    if(SysCtrlRegs.PLLSTS.bit.MCLKSTS)
    {
        // 清除丢时钟标志位
        SysCtrlRegs.PLLSTS.bit.MCLKCLR = 1;
        // 系统停止工作
        ESTOP0;
    }
    // 确保PLL分频为0，如果非0，将其写0；
    if((SysCtrlRegs.PLLSTS.bit.DIVSEL == 2) || (SysCtrlRegs.PLLSTS.bit.DIVSEL == 3))
        // PLL分频寄存器写0；
        SysCtrlRegs.PLLSTS.bit.DIVSEL  = 0;
    // 关闭丢失时钟检测 PLL切换时防止检测到系统时钟报错
    SysCtrlRegs.PLLSTS.bit.MCLKOFF = 1;
    // CLKIN*6=60Mhz   CLKIN = 10Mhz;
    SysCtrlRegs.PLLCR.bit.DIV  = 6;
    // 一直等待，直到PLL时钟锁存；
    while(!SysCtrlRegs.PLLSTS.bit.PLLLOCKS);
    // 丢失时钟检测开启；
    SysCtrlRegs.PLLSTS.bit.MCLKOFF = 0;
    // CLKIN*6/1 = 60Mhz;SYSCLKOUT=60Mhz
    SysCtrlRegs.PLLSTS.bit.DIVSEL = 3;

    // ADC CLK开启
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 0;
    // EPWM7 CLK关闭
    SysCtrlRegs.PCLKCR1.bit.EPWM7ENCLK = 0;
    // EPWM6 CLK关闭
    SysCtrlRegs.PCLKCR1.bit.EPWM6ENCLK = 0;
    // EPWM5 CLK开启
    SysCtrlRegs.PCLKCR1.bit.EPWM5ENCLK = 0;
    // EPWM4 CLK开启
    SysCtrlRegs.PCLKCR1.bit.EPWM4ENCLK = 0;
    // EPWM3 CLK开启
    SysCtrlRegs.PCLKCR1.bit.EPWM3ENCLK = 0;
    // EPWM2 CLK开启
    SysCtrlRegs.PCLKCR1.bit.EPWM2ENCLK = 0;
    // EPWM1 CLK开启
    SysCtrlRegs.PCLKCR1.bit.EPWM1ENCLK = 0;
    // CPU Timer1 CLK开启
    SysCtrlRegs.PCLKCR3.bit.CPUTIMER1ENCLK = 0;
    // CPU Timer0 CLK开启
    SysCtrlRegs.PCLKCR3.bit.CPUTIMER0ENCLK = 0;
    // COMP1 CLK开启
    SysCtrlRegs.PCLKCR3.bit.COMP1ENCLK = 0;
    // ECANA CLK开启
    SysCtrlRegs.PCLKCR0.bit.ECANAENCLK = 0;
    // SCIA CLK关闭
    SysCtrlRegs.PCLKCR0.bit.SCIAENCLK = 0;
    // SPIA CLK关闭
    SysCtrlRegs.PCLKCR0.bit.SPIAENCLK = 0;
    // SPIB CLK关闭
    SysCtrlRegs.PCLKCR0.bit.SPIBENCLK = 0;
    // I2C CLK开启
    SysCtrlRegs.PCLKCR0.bit.I2CAENCLK = 1;
    // TBC CLK关闭
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 0;
    // LINA CLK关闭
    SysCtrlRegs.PCLKCR0.bit.LINAENCLK = 0;
    // HRPWM CLK关闭
    SysCtrlRegs.PCLKCR0.bit.HRPWMENCLK = 0;
    // EQEP CLK关闭
    SysCtrlRegs.PCLKCR1.bit.EQEP1ENCLK = 0;
    // ECAP2 CLK关闭
    SysCtrlRegs.PCLKCR1.bit.ECAP1ENCLK = 0;
    // CPU Timer2 CLK关闭
    SysCtrlRegs.PCLKCR3.bit.CPUTIMER2ENCLK = 0;
    // COMP3 CLK关闭
    SysCtrlRegs.PCLKCR3.bit.COMP3ENCLK = 0;
    // COMP2 CLK关闭
    SysCtrlRegs.PCLKCR3.bit.COMP2ENCLK =0;
    EDIS;
}

/*
** ===================================================================
**     Funtion Name : void I2CA_Init(void)
**     Description :I2C端口初始化
**     Parameters  : none
**     Returns     : none
** ===================================================================
*/
#define OLED_ADD 0x78//I2C设备初始化
void I2CA_Init(void)
{
    EALLOW;

    GpioCtrlRegs.GPAPUD.bit.GPIO28 = 0;    // Enable pull-up for GPIO28 (SDAA)
    GpioCtrlRegs.GPAPUD.bit.GPIO29 = 0;    // Enable pull-up for GPIO29 (SCLA)
    GpioCtrlRegs.GPAQSEL2.bit.GPIO28 = 3;  // Asynch input GPIO28 (SDAA)
    GpioCtrlRegs.GPAQSEL2.bit.GPIO29 = 3;  // Asynch input GPIO29 (SCLA)
    GpioCtrlRegs.GPAMUX2.bit.GPIO28 = 2;   // Configure GPIO28 for SDAA operation
    GpioCtrlRegs.GPAMUX2.bit.GPIO29 = 2;   // Configure GPIO29 for SCLA operation

    //Slave address -  control code 7-bit address
    I2caRegs.I2CSAR = OLED_ADD;
    //Disable
    I2caRegs.I2CMDR.bit.IRS = 0;
    // Prescaler - need 7-12 Mhz on module clk
    I2caRegs.I2CPSC.all = 5;
    // NOTE: must be non zero Tmst = Tmod *[( ICCL + d ) + ( ICCH + d )]   d = 5;
    I2caRegs.I2CCLKL = 60;
    // NOTE: must be non zero Tmst = Tmod *[( ICCL + d ) + ( ICCH + d )]   d = 5;
    I2caRegs.I2CCLKH = 30;
    // Disable  interrupts
    I2caRegs.I2CIER.all = 0;
    // Take I2C out of reset  // Stop I2C when suspended
    I2caRegs.I2CMDR.all = 0x0020;
    // runs free; that is, it continues to operate when a breakpoint occurs
    I2caRegs.I2CMDR.bit.FREE = 0;
    // Enable FIFO mode and TXFIFO-多个缓冲寄存器的功能
    I2caRegs.I2CFFTX.all = 0x6000;
    // Enable RXFIFO, clear RXFFINT,
    I2caRegs.I2CFFRX.all = 0x2040;

    EDIS;
}

