/***********************************************************************************************************************
* 文件名 : r_cg_port.c
* 芯片   : R5F1026A (RL78/G12)
* 工具链 : CC-RL
* 说明   : GPIO 端口方向、数字/模拟模式及初始电平初始化
***********************************************************************************************************************/

#include "r_cg_macrodriver.h"
#include "r_cg_port.h"
/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
#include "r_cg_userdefine.h"

/***********************************************************************************************************************
* 函数名 : R_PORT_Create
* 说明   : 初始化流水灯引脚（P42/P41/P60/P61）与外部看门狗喂狗引脚（P14）
* 参数   : 无
* 返回值 : 无
***********************************************************************************************************************/
void R_PORT_Create(void)
{
    /* 1. 设置初始输出电平：LED0~LED3 初始输出高电平（全灭），P1_4 初始拉低 */
    P1 = _00_Pn4_OUTPUT_0;
    P4 = _02_Pn1_OUTPUT_1 | _04_Pn2_OUTPUT_1;
    P6 = _01_Pn0_OUTPUT_1 | _02_Pn1_OUTPUT_1;

    /* 2. 配置数字/模拟模式：0 = 数字 IO，1 = 模拟/未用 */
    /* P1_4 设为数字口（用于外部看门狗喂狗） */
    PMC1 = _01_PMCn0_NOT_USE | _02_PMCn1_NOT_USE | _04_PMCn2_NOT_USE | _08_PMCn3_NOT_USE | _00_PMCn4_DI_ON |
           _E0_PMC1_DEFAULT;

    /* P4_1、P4_2 设为数字口（保留 bit0，避免影响 P4_0/TOOL0 调试口） */
    PMC4 = _00_PMCn1_DI_ON | _00_PMCn2_DI_ON | _F9_PMC4_DEFAULT;

    /* 3. 配置输入/输出方向：0 = 输出模式，1 = 输入模式 */
    /* P1_4 设为输出（外部看门狗喂狗） */
    PM1 = _01_PMn0_NOT_USE | _02_PMn1_NOT_USE | _04_PMn2_NOT_USE | _08_PMn3_NOT_USE | _00_PMn4_MODE_OUTPUT |
          _E0_PM1_DEFAULT;

    /* P4_1(LED1)、P4_2(LED0) 设为输出（保留 bit0 P4_0/TOOL0 不动） */
    PM4 = _01_PMn0_NOT_USE | _00_PMn1_MODE_OUTPUT | _00_PMn2_MODE_OUTPUT | _F8_PM4_DEFAULT;

    /* P6_0(LED2)、P6_1(LED3) 设为输出（硬件为 N-ch 开漏输出，适合低电平点灯） */
    PM6 = _00_PMn0_MODE_OUTPUT | _00_PMn1_MODE_OUTPUT | _FC_PM6_DEFAULT;
}

/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
