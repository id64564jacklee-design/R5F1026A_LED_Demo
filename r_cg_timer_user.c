/***********************************************************************************************************************
* 文件名 : r_cg_timer_user.c
* 芯片   : R5F1026A (RL78/G12)
* 工具链 : CC-RL
* 说明   : 定时器 TAU0 通道 0 中断服务函数（每 1ms 触发一次，分频产生 10ms 节拍）
***********************************************************************************************************************/

#include "r_cg_macrodriver.h"
#include "r_cg_timer.h"
/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
#include "r_cg_userdefine.h"

/***********************************************************************************************************************
中断向量声明
***********************************************************************************************************************/
#pragma interrupt r_tau0_channel0_interrupt(vect=INTTM00)
/* Start user code for pragma. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
全局变量与函数声明
***********************************************************************************************************************/
/* Start user code for global. Do not edit comment generated here */
static uint16_t cnt = 0U;            /* 1ms 计数器，计满 10 次即 10ms */
extern volatile uint8_t reach_10ms;  /* 10ms 到达标志（供 r_main.c 主循环查询） */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
* 函数名 : r_tau0_channel0_interrupt
* 说明   : INTTM00 定时中断服务函数（每 1ms 进入一次）
* 参数   : 无
* 返回值 : 无
***********************************************************************************************************************/
static void __near r_tau0_channel0_interrupt(void)
{
    /* Start user code. Do not edit comment generated here */
    cnt++;
    if (cnt >= 10U)
    {
        cnt = 0U;
        reach_10ms = 1U;  /* 满 10ms 置位标志，驱动主循环任务 */
    }
    /* End user code. Do not edit comment generated here */
}

/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
