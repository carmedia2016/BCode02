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
//PWM1初始化函数声明
void EPWMInit(void);
//ADC采样初始化配置函数声明
void ADCInit(void);
//OLED使用IIC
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
    //PWM1初始化
    EPWMInit();
    //ADC采样初始化配置
    ADCInit();
    //IC2初始化
    I2CA_Init();
   //延时5mS后
    DELAY_US(5000);
    //初始化显示屏
    MX_OLED_Init();

    EALLOW;
    //开启PWM计时器TB模块时钟功能
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1;
    EDIS;

    for(;;)
    {
        //延时500ms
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
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 1;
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

/*****************************************************************************
 * 函    数:void EPWMInit(void)
 * 功    能:EPWM1A/B初始化，互补配置；50kHz,占空比50%；触发ADC采样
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

    //使能SOCA触发功能
    EPwm1Regs.ETSEL.bit.SOCAEN  = 1;
    //Cnt=PERIOD信号
    EPwm1Regs.ETSEL.bit.SOCASEL = 2;
    //立即触发Generate pulse on 1st event
    EPwm1Regs.ETPS.bit.SOCAPRD  = 1;

    EDIS;
}
/*****************************************************************************
 * 函    数: ADCInit(void)
 * 功    能:输出电压采样(ADCINTA0);
 *          输出电流采样(ADCINTB0);
 *          温度采样(ADCCINTA3,ADCINTB1);
 *          滑动变阻器采样(ADCINTA1);
 * Parameters  : none
 * Returns     : none
*****************************************************************************/
void ADCInit(void)
{
    EALLOW;
    // ADC 采集数据允许倍覆盖；
    AdcRegs.ADCCTL2.bit.ADCNONOVERLAP = 0;
    // ADCCLK = SYSCLKOUT(60Mhz)
    AdcRegs.ADCCTL2.bit.CLKDIV2EN=0;
    // ADC ONESHOT不启动
    AdcRegs.SOCPRICTL.bit.ONESHOT = 0;

    // SOC0~1，SOC2~3,SOC4~5同时采样；
    AdcRegs.ADCSAMPLEMODE.bit.SIMULEN0=1;
    AdcRegs.ADCSAMPLEMODE.bit.SIMULEN2=1;
    AdcRegs.ADCSAMPLEMODE.bit.SIMULEN4=1;
    // SOC0~5优先级最高
    AdcRegs.SOCPRICTL.bit.SOCPRIORITY = 0x06;

    // SOC0<->ADCINTA0  ADC_VOUT输出电压
    // SOC0<->ADCINTB0  ADC_IOUT输出电流
    AdcRegs.ADCSOC0CTL.bit.CHSEL = 0;
    // ePWM1 SOCA触发采样
    AdcRegs.ADCSOC0CTL.bit.TRIGSEL = 5;
    // 采样窗口16*CLK
    AdcRegs.ADCSOC0CTL.bit.ACQPS   = 0x15;

    // SOC2<->ADCINTA1  ADC_VADJ电位器电压
    // SOC3<->ADCINTB1  DC_MOS_T散热器温度
    AdcRegs.ADCSOC2CTL.bit.CHSEL = 1;
    // ePWM1 SOCA触发采样
    AdcRegs.ADCSOC2CTL.bit.TRIGSEL = 5;
    // 采样窗口16*CLK
    AdcRegs.ADCSOC2CTL.bit.ACQPS   = 0x15;

    // SOC4<->ADCINTA3  散热器温度
    // SOC5<->ADCINTB3  ***
    AdcRegs.ADCSOC4CTL.bit.CHSEL = 3;
    // ePWM1 SOCA触发采样
    AdcRegs.ADCSOC4CTL.bit.TRIGSEL = 5;
    // 采样窗口16*CLK
    AdcRegs.ADCSOC4CTL.bit.ACQPS   = 0x15;

    // ADC 模拟电路内部核模块上电
    AdcRegs.ADCCTL1.bit.ADCPWDN = 1;
    // ADC 参考电路内部核模块上电
    AdcRegs.ADCCTL1.bit.ADCREFPWD = 1;
    // ADC Bandgap电路内部核模块上电
    AdcRegs.ADCCTL1.bit.ADCBGPWD = 1;
    // ADC启动；
    AdcRegs.ADCCTL1.bit.ADCENABLE = 1;
    // ADC开始 转换前延迟1ms
    DELAY_US(1000l);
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
#define OLED_ADD 0x78//OLED显示屏地址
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
