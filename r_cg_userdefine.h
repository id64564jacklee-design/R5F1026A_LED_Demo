/***********************************************************************************************************************
* 文件名 : r_cg_userdefine.h
* 芯片   : R5F1026A (RL78/G12)
* 工具链 : CC-RL
* 说明   : 用户自定义引脚宏定义（参考 SA628_down_board 工程格式）
***********************************************************************************************************************/

#ifndef _USER_DEF_H
#define _USER_DEF_H

#include "r_cg_macrodriver.h"

/* 端口位域简化宏定义 */
#define P1_0    P1_bit.no0
#define P1_1    P1_bit.no1
#define P1_2    P1_bit.no2
#define P1_3    P1_bit.no3
#define P1_4    P1_bit.no4
#define P2_0    P2_bit.no0
#define P2_1    P2_bit.no1
#define P2_2    P2_bit.no2
#define P2_3    P2_bit.no3
#define P4_0    P4_bit.no0
#define P4_1    P4_bit.no1
#define P4_2    P4_bit.no2
#define P6_0    P6_bit.no0
#define P6_1    P6_bit.no1
#define P12_1   P12_bit.no1
#define P12_2   P12_bit.no2
#define P13_7   P13_bit.no7

/***********************************************************************************************************************
用户定义区域
***********************************************************************************************************************/
/* Start user code for function. Do not edit comment generated here */
/* 4 路流水灯引脚定义（低电平点亮：0 = 亮，1 = 灭） */
#define LED0    P4_2    /* Pin 2  (P42，推挽输出) */
#define LED1    P4_1    /* Pin 3  (P41，推挽输出) */
#define LED2    P6_0    /* Pin 11 (P60，N-ch 开漏输出) */
#define LED3    P6_1    /* Pin 12 (P61，N-ch 开漏输出) */

/* 外部看门狗喂狗引脚（兼容 SA628 底板 U8 XC6121） */
#define WD_PIN  P1_4    /* Pin 13 (P14) */
/* End user code. Do not edit comment generated here */
#endif
