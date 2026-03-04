/****************************************************************************************
  * @author  文七电源设计
  * @淘宝店铺链接：https://shop227154945.taobao.com
  * @file : ISR1.c
  * @brief: 200uS中断相关函数
  * @version V1.0
  * @date 08-02-2021
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
  * @Copyright著作权文七电源所有
  * @attention
  ******************************************************************************
  */
#include "ISR1.h"
#include "Function.h"
#include "DSP28x_Project.h"

struct  _ADI SADC={0};
/** ===================================================================
**     Funtion Name :   __interrupt void ISR_20US(void)
**     Description :   中断优先级为Level1，执行参数采样,PWM寄存器更新等。
**     Parameters  :无
**     Returns     :无
** ===================================================================*/
__interrupt void ISR_20US(void)
{
    ADCSample(); //ADC采样函数，采样输出电压电流等相关温度信息
    RegReflash();   //PWM寄存器更新，频率更新
    FastProtection();   //模块快速保护函数，输出短路等

    CpuTimer0Regs.TCR.bit.TIF = 1;    //请中断标志位
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;
}
/*
** ===================================================================
**     Funtion Name :   void ADCSample(void)
**     Description :    采样输出电压、输出电流、滑动变阻器电压值（输出电压参考值设置）并对其求平均
**     Parameters  :
**     Returns     :
** ===================================================================
*/
void ADCSample(void)
{
    //滑动平均求和中间变量
    static long VSum = 0,ISum = 0;

    //输出电压,ADC本身为Q12位，统一将采样更换成Q15 （左移3位）
    SADC.Vout = AdcResult.ADCRESULT0<<3;
    //运放有零偏
    if(SADC.Vout<200)     SADC.Vout=0;
    //输出电流Q15(减去硬件上的偏置)
    SADC.Iout = (AdcResult.ADCRESULT1<<3)-SADC.IoutOffset;
    //采样限制，限制DSP采样本身存在零偏的情况
    if(SADC.Iout<0)     SADC.Iout=0;
    //采样滑动变阻器值（参考电压）Q15
    SADC.Vadj = AdcResult.ADCRESULT2<<3;
    //散热器温度Q15-MOS温度
    SADC.SinkT1 = AdcResult.ADCRESULT3<<3;
    //散热器温度Q15-二极管温度
    SADC.SinkT2 = AdcResult.ADCRESULT4<<3;

    //输出电压采样滑动求平均
    VSum =SADC.Vout+VSum-(VSum>>8);
    SADC.VAvg =VSum>>8;
    //输出电流采样滑动求平均
    ISum =SADC.Iout+ISum-(ISum>>8);
    SADC.IAvg =ISum>>8;
}

/*
** ===================================================================
**     Funtion Name : void RegReflash(void)
**     Description :  PWM寄存器更新函数，更新频率周期值，更新LLC运行频率
**     Parameters  :无
**     Returns     :无
** ===================================================================
*/
void RegReflash(void)
{
	//定义频率对应的周期量
    static long  Period = MIN_BURST;
	
    //开环频率 50KHZ  60M/2/50K=600
    ID2DCtrValue.PD = 600;
    //MaxPD值启动时逐渐减小，用以高频和小占空比启动，限制启动电流过冲
    if(ID2DCtrValue.PD > ID2DCtrValue.MaxPD)
        ID2DCtrValue.PD = ID2DCtrValue.MaxPD;
    if(ID2DCtrValue.DT<MIN_DT)
        ID2DCtrValue.DT = MIN_DT;

    Period = ID2DCtrValue.PD ;
	EALLOW;
	//跟新周期值
	EPwm1Regs.TBPRD =Period;
	//更新比较值
	EPwm1Regs.CMPA.half.CMPA=Period>>1;
	//更新寄存器值
	EPwm1Regs.DBFED= ID2DCtrValue.DT;
	EPwm1Regs.DBRED =ID2DCtrValue.DT;
	EDIS;
}
/*
** ===================================================================
**     Funtion Name :void FastProtection(void)
**     Description :  保护函数，输出短路保护和原边硬件过流封波
**     Parameters  :无
**     Returns     :无
** ===================================================================
*/
void FastProtection(void)
{
    if(DF.SMFlag!=Init)
    {
        //输出短路保护
        ShortOff();
        //LLC原边硬件过流封波
        HwOpp();
        //PFC_OK信号检测
        PFCokCheck();
    }
}
