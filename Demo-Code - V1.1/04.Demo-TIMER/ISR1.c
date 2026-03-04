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
#include "DSP28x_Project.h"

/** ===================================================================
**     Funtion Name :   __interrupt void ISR_20US(void)
**     Description :   中断优先级为Level1
**     Parameters  :无
**     Returns     :无
** ===================================================================*/
__interrupt void ISR_20US(void)
{
    static long Cnt=0;

    //计时器累加
    Cnt++;
    if(Cnt>25000)//20us中断，计时500mS，绿灯闪烁
    {
        Cnt=0;//计时器复位
        GpioDataRegs.GPBTOGGLE.bit.GPIO32 = 1;//绿灯电平翻转
    }

    CpuTimer0Regs.TCR.bit.TIF = 1;    //请中断标志位
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;
}

