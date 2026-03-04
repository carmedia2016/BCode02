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

//******************函数声明*********************//
//系统时钟初始化函数声明
void SysCtrlInit(void);
//PWM1初始化函数声明
void EPWMInit(void);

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
    //PWM1初始化
    EPWMInit();

    EALLOW;
    //开启PWM计时器TB模块时钟功能
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1;
    EDIS;

    for(;;)
    {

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
    SysCtrlRegs.PCLKCR1.bit.EPWM1ENCLK = 1;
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
    SysCtrlRegs.PCLKCR0.bit.I2CAENCLK = 0;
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

/*****************************************************************************
 * 函    数:void EPWMInit(void)
 * 功    能:EPWM1A/B初始化，互补配置；50kHz,占空比50%；
 * Parameters  : none
 * Returns     : none
*****************************************************************************/
void EPWMInit(void)
{
    EALLOW;
    //预设GPIO0/1为PWM复用功能口
    GpioCtrlRegs.GPAMUX1.bit.GPIO0=1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO1=1;

    //50KHZ，计时上升下降沿方式，60M的主频，60M/2/50KHZ=600
    EPwm1Regs.TBPRD =600;
    //不相移，计数器与时钟信号同步
    EPwm1Regs.TBPHS.half.TBPHS = 0;
    //采用向上计数模式；
    EPwm1Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
    //禁用相移功能 Master方式
    EPwm1Regs.TBCTL.bit.PHSEN = TB_DISABLE;
    // 使用镜像寄存器,不直接操作TBPRD寄存器
    EPwm1Regs.TBCTL.bit.PRDLD = TB_SHADOW;
    // CTR = ZERO 时，发出同步时钟，
    EPwm1Regs.TBCTL.bit.SYNCOSEL = TB_CTR_ZERO;
    // TBCLK时钟分频； TBCLK = SYSCLKOUT/(CLKDIV * HSPCLKDIV),CLKDIV = 1;
    EPwm1Regs.TBCTL.bit.CLKDIV=TB_DIV1;
    // HSPCLKDIV = 1;  TBCLK = SYSCLKOUT(60Mhz);
    EPwm1Regs.TBCTL.bit.HSPCLKDIV=TB_DIV1;
    // CMPA寄存器使用镜像模式；
    EPwm1Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    // CMPB寄存器使用镜像模式；
    EPwm1Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
    // 当CTR = 0 时，将CMPA镜像中的数据加载到CMPA执行寄存器中；
    EPwm1Regs.CMPCTL.bit.LOADAMODE = CC_CTR_PRD;
    // 当CTR = 0 时，将CMPB镜像中的数据加载到CMPA执行寄存器中；
    EPwm1Regs.CMPCTL.bit.LOADBMODE = CC_CTR_PRD;
    // 当CTR = 0,拉高
    EPwm1Regs.AQCTLA.bit.CAU = AQ_SET;
    // 当CTR = PERIOD，拉低
    EPwm1Regs.AQCTLA.bit.CAD= AQ_CLEAR;
    // enable Dead-band module  DBA_ALL
    EPwm1Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
    // 上升沿延迟器输出端口不翻转，下升沿延迟器输出端口翻转；
    EPwm1Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC;
    //死区20*1/60MHz    20/（2*600）=1.6%的死区
    EPwm1Regs.DBFED = 20;
    //死区20*1/60MHz  20/（2*600）=1.6%的死区
    EPwm1Regs.DBRED = 20;
    //50%占空比
    EPwm1Regs.CMPA.half.CMPA = 300;

    EDIS;
}
