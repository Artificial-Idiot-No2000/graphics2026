# 实验二　日地月系统

按[运行说明](../README.md)在上一级目录执行 build.ps1，然后运行 .\Orbit.exe。

![点选太阳、地球和月球，观察公转及日食、月食](orbit.gif)

太阳中心为点光源。程序将图片按经纬度映射到球面，在顶点着色器中变换位置和法线，在片段着色器中计算光照、地球夜景与天体遮挡。单击时从鼠标位置发射射线，显示最近命中球体的名称。球体大小、距离和周期采用演示比例。

| 操作 | 效果 |
| --- | --- |
| 单击天体 | 显示 SUN、EARTH 或 MOON，单击空白处取消 |
| E | 在日食、月食和正常运行间切换 |
| 左键拖动、滚轮 | 旋转视角、缩放 |
| 空格 | 暂停或继续 |
| R | 恢复初始视角、运动时间和正常模式 |

着色器和拾取逻辑见 [Orbit.cpp](Orbit.cpp)。太阳图片用噪声生成。地球表面、夜景和月球图片来自 [Three.js 示例贴图](https://github.com/mrdoob/three.js/tree/dev/examples/textures/planets)，原文件为 earth_atmos_2048.jpg、earth_lights_2048.png 和 moon_1024.jpg，已转换为 PPM。
