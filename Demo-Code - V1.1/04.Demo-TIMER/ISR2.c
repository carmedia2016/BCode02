/****************************************************************************************
  * @author  文七电源设计
  * @淘宝店铺链接：https://shop227154945.taobao.com
  * @file : ISR2.c
  * @brief: 5毫秒中断
  * @version V1.0
  * @date 08-02-2021
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
  * @Copyright著作权文七电源所有
  * @attention
  ******************************************************************************
  */
#include "ISR2.h"
#include "DSP28x_Project.h"

/** ===================================================================
**     Funtion Name : __interrupt void ISR_200Hz(void)
**     Description :   中断优先级为Level2，
**     Parameters  :
**     Returns     :
** ===================================================================*/
__interrupt void ISR_200Hz(void)
{
    static long Cnt=0;

    //实现中断嵌套，保证环路控制中断优先级最高
    IER = M_INT1;  // 开中断INT1
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;
    __asm("  NOP");
    EINT;  // Enable Global interrupt INTM

    //计时器累加
    Cnt++;
    if(Cnt>200)//5mS中断，计时1S，黄灯闪烁
    {
        Cnt=0;//计时器复位
        GpioDataRegs.GPATOGGLE.bit.GPIO22 = 1;//绿灯电平翻转
    }

    CpuTimer1Regs.TCR.bit.TIF = 1;//清中断标志位
    return;
}

