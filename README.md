# 基于 R5F1026A 设计的简单流水灯（新手学习参考）

> **定位**：瑞萨（Renesas）RL78/G12 单片机入门级 4 路非阻塞流水灯示例工程，采用瑞萨官方 **Code Generator 模块化风格** 编写，适合从 51/STM32 转向瑞萨 RL78 平台的**新手学习参考**。

---

## 一、开发平台与硬件信息

| 项目 | 说明 |
| :--- | :--- |
| **目标芯片** | Renesas **R5F1026A**（RL78/G12 系列，20-Pin，16 KB Flash / 1.5 KB RAM） |
| **开发 IDE** | **Renesas CS+ for CC**（V8.08.00 及以上） |
| **编译器** | **CC-RL**（V1.11.00） |
| **调试/烧录器** | E1 / E2 / E2 Lite（单线 `TOOL0` 接口） |
| **系统时钟** | 内部高速振荡器 `fIH = 24 MHz`（`User Option Byte = 0xEF7FE0`：片内 WDT 关/改用外置 XC6121、LVD 2.81V/2.75V 复位保护、24MHz HS 模式；`OCDBG = 0x85` 且预留 `3E00-3FFF` 调试监控区） |
| **定时机制** | TAU0 CH0 产生 **1 ms** 硬件定时中断 → 分频 **10 ms** 主循环节拍 → 每 **200 ms** 切换一格流水灯 |

---

## 二、4 路 LED 引脚分配与硬件接法

### 1. 引脚清单

| 宏定义 | 端口位 | `R5F1026A` 物理引脚 | 输出模式 | 功能说明 |
| :--- | :--- | :---: | :--- | :--- |
| **`LED0`** | `P4_2` (`P4_bit.no2`) | **Pin 2** | 数字推挽输出 | 第 1 路流水灯（低电平点亮） |
| **`LED1`** | `P4_1` (`P4_bit.no1`) | **Pin 3** | 数字推挽输出 | 第 2 路流水灯（低电平点亮） |
| **`LED2`** | `P6_0` (`P6_bit.no0`) | **Pin 11** | **N-ch 开漏输出** | 第 3 路流水灯（低电平点亮） |
| **`LED3`** | `P6_1` (`P6_bit.no1`) | **Pin 12** | **N-ch 开漏输出** | 第 4 路流水灯（低电平点亮） |
| **`WD_PIN`** | `P1_4` (`P1_bit.no4`) | **Pin 13** | 数字推挽输出 | 外部看门狗喂狗信号（每 10 ms 翻转一次，兼容带外置看门狗的底板） |

### 2. 硬件接法（必须注意）

由于 RL78/G12 的 **`P60`（Pin 11）和 `P61`（Pin 12）为 N-ch 开漏输出引脚**（只能灌电流拉低，无法主动输出高电平），因此 **4 颗 LED 统一采用低电平点亮（灌电流）接法**：

```text
+3.3V ──[ 限流电阻 1kΩ ]──►|──(LED正极 → 负极)──► MCU 引脚 (Pin 2 / Pin 3 / Pin 11 / Pin 12)
```

- 引脚输出 **`0`（低电平）**：LED **点亮**
- 引脚输出 **`1`（高电平/高阻）**：LED **熄灭**
- **调试口保护**：初始化 `PMC4`/`PM4` 时仅操作 `bit1`、`bit2`，完整保留 `P40`（Pin 4 / `TOOL0`）用于仿真与烧录。

---

## 三、工程文件结构

采用瑞萨 Code Generator 标准分层结构，便于新手对照官方例程学习：

```text
R5F1026A_LED_Demo/
├── test_1_0.mtpj          # CS+ for CC 工程文件（已配好 24MHz 选项字节 EF7FE0 与片上调试 0x85 / 3E00-3FFF）
├── test_1_0.rcpe          # Renesas 通用工程文件（与 test_1_0.mtpj 同步）
├── r_main.c               # 主函数：10ms 节拍喂狗 + 200ms 非阻塞 4 路流水灯逻辑
├── r_systeminit.c         # 上电硬件总初始化（hdwinit -> R_Systeminit）
├── r_cg_userdefine.h      # 端口位域简化宏与 LED0~LED3 / WD_PIN 定义
├── r_cg_port.c / .h       # GPIO 数字模式与输入/输出方向初始化
├── r_cg_port_user.c       # GPIO 端口模块用户扩展文件
├── r_cg_timer.c / .h      # TAU0 CH0 1ms 间隔定时器驱动
├── r_cg_timer_user.c      # INTTM00 1ms 定时中断服务函数（生成 reach_10ms 标志）
├── r_cg_cgc.c / .h        # 内部 24MHz 时钟初始化
├── r_cg_cgc_user.c        # 复位源读取函数（R_CGC_Get_ResetSource）
├── r_cg_macrodriver.h     # 通用数据类型与中断控制宏（EI / DI / NOP）
├── iodefine.h             # R5F1026A 芯片 SFR 寄存器与位域定义
├── cstart.asm / stkinit.asm # 启动与堆栈初始化汇编
├── .gitignore             # 过滤 CS+ 编译产物、手册缓存与个人布局文件
└── README.md              # 本说明文档
```

---

## 四、编译与烧录步骤

1. 使用 **Renesas CS+ for CC** 打开本目录下的 `test_1_0.mtpj`。
2. **注意路径要求**：请将本工程放在**纯英文、无空格**的本地磁盘路径下（瑞萨工具链要求）。
3. 按 **`F7`**（`Build Project`）编译工程，确认 `0 Error, 0 Warning`。
4. **切换调试工具**：工程默认调试工具为 `RL78 Simulator`（24 MHz，无硬件时可直接用于软件仿真）；真机下载前，请在 CS+ 左侧 `Project Tree` 右键 `RL78 Simulator (Debug Tool)` → `Using Debug Tool` → 选择实际使用的 **`RL78 E1 (Serial)` / `RL78 E2` / `RL78 E2 Lite`**，并确认仿真器供电选项与底板 **+3.3V** 电源一致（底板已供电时请关闭仿真器对外供电，避免冲突或过压）。
5. 连接 E1 / E2 / E2 Lite 仿真器至目标板 `TOOL0`、`RESET`、`VDD`、`GND`，按 **`F6`**（`Build & Download`）下载固件，按 **`F5`** 运行即可看到 4 颗 LED 按 200 ms 间隔依次循环点亮。
6. **中文注释显示**：所有含中文注释的核心源码均采用 **UTF-8（带 BOM）+ CRLF** 保存，CS+ 可直接正常识别中文注释。
