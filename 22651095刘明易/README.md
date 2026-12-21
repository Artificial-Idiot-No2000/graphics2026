# 计算机动画与人机交互

刘明易 · 22651095

- [实验一：正方形与四旋翼动画（含两段演示）](Lab1/README.md)
- [实验二：日地月系统（含点选、光照与食相演示）](Lab2/README.md)

## 编译和运行

Windows 10/11 x64，MinGW-w64 GCC/G++ 12.2，支持 OpenGL 2.1 兼容模式和 GLSL 1.20 的显卡驱动。将 MinGW-w64 的 bin 目录加入 PATH，确保 PowerShell 可以找到 gcc、g++、curl.exe 和 tar.exe。

请保留整个个人目录。在仓库根目录打开 PowerShell，执行以下命令。

~~~powershell
cd .\22651095刘明易
.\build.ps1
~~~

首次编译会从 GitHub 下载 GLFW 3.4 和 GLM 1.0.1，核对 SHA-256 后解压到 build 目录。后续可复用已下载的压缩包。编译成功后在当前目录任选一个程序运行。

~~~powershell
.\Square.exe
.\Rotor.exe
.\Orbit.exe
~~~

三个程序共用 scene.hpp 和 assets 目录。保留可执行文件旁的 assets 文件夹，按 Esc 退出。图形函数加载器取自 [LearnOpenGL 的 GLAD](https://github.com/JoeyDeVries/LearnOpenGL/blob/master/src/glad.c)，头文件和实现位于 vendor。
