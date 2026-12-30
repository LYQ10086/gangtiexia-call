# 肛铁侠 2.1 · 来电版
这是桌面版和离线体验版共用的源代码。角色来自用户提供的形象及生成的配套动作。坐姿画面、倒数、节拍伴奏、短音效与节奏时间点沿用用户已有的《肛铁侠 4.0》项目。来电为本地合成的电话提示音。

## 构建

在带 GCC 14、GNU binutils（支持 i386pep）、libLLVM-19.so、Python 3 和 Bash 的 x86_64 Linux 环境中，从本目录执行以下命令。输出在 dist 子目录下，无需联网。源码中的资源已经备齐。

    mkdir -p work dist
    python3 pack.py
    python3 make_demo.py


## 验证

    gcc -std=c11 -O2 -Wall -Wextra src/test.c -o work/test
    ./work/test
    objdump -p dist/GangTieXia.exe

src/test.c 使用可控时钟和模拟系统接口，覆盖指定时间、间隔、延期、免打扰、跨天、暂停和恢复、全部 57 拍及打卡记录。Windows 托盘、音频和自启动行为仍需在目标设备验证。

## 结构

- src/common.h 管理计时、提醒日程、草稿和记录。
- src/paint.h 管理公用界面和控件区域。
- src/win.c、src/winapi.h 实现 Windows 消息循环、GDI 与 GDI+ 绘图、托盘及本地配置。
- pack.py 调用 GCC 生成 Microsoft x64 ABI 汇编，经 LLVM 输出 COFF，使用 PE 链接器生成程序。构建时 work 中的 DLL 只用来生成导入库，不与应用一起分发。
- make_demo.py 将共用逻辑使用的有限 C 语法转换为 JavaScript，并把图像资源嵌入离线页面。修改公用代码时要同步测试两种构建。
