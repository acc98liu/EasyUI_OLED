# EasyUI OLED — OLED 工程合集

一个仓库收齐同一条技术线的全部 OLED 工程：从 STM32F103 + SSD1312 裸屏
开发板上的 Easy_UI 动画框架，到 Arduino Uno 环境控制器，再到抽离出的
纯 C UI 动画库。三者是同一套 UI 思想（PD 运动器、列表/对话框、页面
滑动过渡）在不同平台上的演进。

![EasyUI 开发板正面](stm32-easyui/hardware/board-front.jpg)

## 目录

| 子工程 | 内容 | 原始仓库 |
|---|---|---|
| [`stm32-easyui/`](stm32-easyui/) | 原 STM32 工程：EasyUI 开发板硬件（原理图 / Gerber / BOM / 实物图）+ Easy_UI 框架固件源码 | 本仓库首发 |
| [`arduino-tem-oled-key/`](arduino-tem-oled-key/) | Tem_OLED_Key：框架移植到 Arduino Uno 的教室环境控制器（DHT11 / PIR / 光敏 / 蜂鸣器） | [acc98liu/Tem_OLED_Key](https://github.com/acc98liu/Tem_OLED_Key) |
| [`library-ssd1306-ssd1312-ui/`](library-ssd1306-ssd1312-ui/) | SSD1306_SSD1312_UI：纯 C UI 动画 + 按键库，只依赖 I2C 协议流，含 Arduino / STM32 示例与回归工程 | [acc98liu/SSD1306_SSD1312_UI](https://github.com/acc98liu/SSD1306_SSD1312_UI) |

后两个子目录是其原始仓库的完整副本（历史记录在原仓库）；本仓库作为
统一入口与归档树，STM32 软硬件部分在此首次公开。

## 演进线

1. **STM32 原型**（2025-08）：自制 37 × 23.5 mm 四层开发板，
   STM32F103C8T6 直驱 SSD1312 裸屏，TIM2 20 ms 节拍驱动 PD 运动器，
   实现图标页 / 列表页 / 对话框的平滑动画 UI。
2. **Arduino 移植**（2025-11）：框架与驱动移植到 ATmega328P
   （字库进 PROGMEM、软件 I2C 快速驱动把整帧刷新从 214 ms 压到
   33.8 ms），落地为带传感器与执行器的环境控制器 Tem_OLED_Key。
3. **抽库**（2025-12）：把 UI 框架从应用中剥离为平台无关的纯 C 库
   SSD1306_SSD1312_UI——页面注册、滑动过渡、弹窗、待机、帧调度
   全部库化，并以 Tem_OLED_Key 回归改造验证行为等价。

## 致谢

OLED 驱动与字模数据承自江协科技 STM32 例程（OLED 驱动 V2.0）；
SSD1312 初始化参数经原工程实物验证（7.5 V 电荷泵、外部 IREF
560 kΩ、页寻址模式）。

## 许可证

MIT，见 [LICENSE](LICENSE)。江协科技驱动部分版权归其原作者，
此处按学习交流用途收录并标注出处。
