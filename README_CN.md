# RM_final_exam

![Version](https://img.shields.io/badge/Version-1.0.1-brightgreen.svg)&nbsp;&nbsp;![Build](https://img.shields.io/badge/Build-Passed-success.svg)&nbsp;&nbsp;![License](https://img.shields.io/badge/License-AGPL-blue.svg)

[English](./README.md)/中文

***

### 简介

&nbsp;&nbsp;&nbsp;&nbsp;本项目的开发目的是为了完成D类功放的考核。本项目基于stm32g474芯片，实现了…………功能。stm32g474rbt6芯片具有HRTIM外设和差分ADC等特别外设的特性，是较为优秀的解决方案。下图为模块的成品图展示。

![image1](./docs/image1.jpg)

***

### 开发工具

+ EDA工具：KiCAD 9.0
+ 编译工具链：arm-none-embed-gcc
+ 调试工具：openocd-v0.12.0-i686-w64-mingw32 (2023-05-05-13:43)
+ 集成开发工具：CLion 2025.2
+ 烧录工具： openocd

***

### 目录结构

+ circuit：基于KiCAD的原理图及PCB设计

+ docs：README相关的图片及文档

+ progam：程序源码

**注意：生产制造相关的Gerber、BOM、POS文件及程序固件均在仓库的Release中发布**

***

### 电路设计

#### 原理图设计要点

&nbsp;&nbsp;&nbsp;&nbsp;采样电路设计：由于需要避免音频输入和后级偏置的直接连接，避免偏执电压倒灌进音频输入源，避免对输入源的干扰，所以采用交流耦合＋偏置电压的方案

&nbsp;&nbsp;&nbsp;&nbsp;放大电路设计：由于需要将小信号进行放大，所以采用了半桥和全桥电路两种方案。在设计时要注意将功率地和模拟地进行分离，用磁珠进行连接。



#### PCB布局布线要点

1. 晶振和谐振电容底部最好挖空不铺铜。
2. 电源线线宽应尽量大于0.3mm。

***

### 固件烧录

&nbsp;&nbsp;&nbsp;&nbsp;用clion下载烧录


### 许可证

源代码根据[LGPL-v3.0条款许可证](.//LICENSE)发布。

**组织：DynamicX <br>
维护人：钟志杰，1803231590@qq.com