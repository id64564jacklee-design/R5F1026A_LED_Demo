/***********************************************************************************************************************
* 文件名 : r_main.c    的骄傲丽江大理简单啦
* 芯片   : R5F1026A (RL78/G12)
* 工具链 : CC-RL
* 说明   : 主程序入口——基于 10ms 定时节拍的 4 路非阻塞流水灯（参考 SA628_down_board 工程格式）
***********************************************************************************************************************/

#include "r_cg_macrodriver.h"
#include "r_cg_cgc.h"
#include "r_cg_port.h"
#include "r_cg_timer.h"
/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
#include "r_cg_userdefine.h"

/***********************************************************************************************************************
全局变量与函数声明
***********************************************************************************************************************/
/* Start user code for global. Do not edit comment generated here */
volatile uint8_t reach_10ms = 0U;   /* 10ms 节拍标志（由 1ms 定时中断置 1） */
static uint8_t led_cnt  = 0U;       /* 流水灯延时计数（每 10ms 加 1） */
static uint8_t led_step = 0U;       /* 当前点亮的 LED 序号：0~3 循环 */

static void led_show(uint8_t step);
/* End user code. Do not edit comment generated here */
void R_MAIN_UserInit(void);

/***********************************************************************************************************************
* 函数名 : main
* 说明   : 主函数，启动定时器后每 10ms 喂狗，每 200ms 切换一格流水灯
* 参数   : 无
* 返回值 : 无   
***********************************************************************************************************************/
void main(void)
{
    R_MAIN_UserInit();
    /* Start user code. Do not edit comment generated here */
    R_TAU0_Channel0_Start();        /* 启动 1ms 定时器，开始产生 10ms 节拍 */
    led_show(0U);                   /* 上电先点亮第 1 颗灯 LED0 */

    while (1U)
    {
        if (reach_10ms == 1U)
        {
            reach_10ms = 0U;        /* 清除 10ms 标志 */

            /* 每 10ms 喂外部看门狗（翻转 P1_4）并喂片内看门狗 */
            WD_PIN = ~WD_PIN;
            WDTE = 0xACU;

            /* 每 20 x 10ms = 200ms 移动一格流水灯 */
            led_cnt++;
            if (led_cnt >= 20U)
            {
                led_cnt = 0U;
                led_step = (uint8_t)((led_step + 1U) & 0x03U);  /* 0 -> 1 -> 2 -> 3 -> 0 循环 */
                led_show(led_step);
            }
        }
    }
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
* 函数名 : R_MAIN_UserInit
* 说明   : 进入主循环前的用户初始化（开启全局中断）
* 参数   : 无
* 返回值 : 无
***********************************************************************************************************************/
void R_MAIN_UserInit(void)
{
    /* Start user code. Do not edit comment generated here */
    EI();                           /* 开启全局中断 */
    /* End user code. Do not edit comment generated here */
}

/* Start user code for adding. Do not edit comment generated here */
/***********************************************************************************************************************
* 函数名 : led_show
* 说明   : 根据步数 step (0~3) 点亮对应 LED，其余熄灭（低电平点亮）
* 参数   : step - 当前亮灯位置 (0:LED0/P42, 1:LED1/P41, 2:LED2/P60, 3:LED3/P61)
* 返回值 : 无
***********************************************************************************************************************/
static void led_show(uint8_t step)
{
    LED0 = (step == 0U) ? 0U : 1U;  /* Pin 2  (P42) */
    LED1 = (step == 1U) ? 0U : 1U;  /* Pin 3  (P41) */
    LED2 = (step == 2U) ? 0U : 1U;  /* Pin 11 (P60) */
    LED3 = (step == 3U) ? 0U : 1U;  /* Pin 12 (P61) */
}
/* End user code. Do not edit comment generated here */
