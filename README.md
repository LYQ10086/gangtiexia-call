# 肛铁侠 2.1 · 来电版

[English](README.en.md) · [在线体验](https://lyq10086.github.io/gangtiexia-call/) · [Windows 下载](https://github.com/LYQ10086/gangtiexia-call/releases)

**别人打电话找你聊天，它打电话喊你提肛。**

一款有趣的桌面盆底肌练习提醒工具。自定义时间，到点收到小黄的模拟来电，接听后开启 57 拍节奏跟练。

![主界面](screenshots/dashboard.png)

## 下载与使用

1. 在 [Releases](https://github.com/LYQ10086/gangtiexia-call/releases) 下载 Windows x64 压缩包。
2. 如果旧版正在运行，从系统托盘退出旧版。解压后双击 `GangTieXia.exe`。
3. 点「设置来电时间」选择指定时间或间隔提醒。时长可精确到秒。
4. 点「模拟来电」体验接听后的动作和节奏。

也可使用 [网页体验版](https://lyq10086.github.io/gangtiexia-call/)。浏览器版需要保持页面打开，后台计时可能延迟。Windows 版无需安装，可在系统托盘保持运行，默认不启用开机自启。

| 自定义时间 | 模拟来电 |
| --- | --- |
| ![自定义](screenshots/custom-time.png) | ![来电](screenshots/incoming-call.png) |

![节奏跟练](screenshots/practice.png)

## 功能

- 指定时刻、任意分秒间隔、单次倒计时
- 自定义延后、暂停、重复日期、免打扰
- 模拟来电，支持接听、挂断和低调模式
- 57 拍跟练及自定义练习节奏
- 本机打卡统计、后台托盘、可选自启
- 离线运行、无需注册，无摄像头或麦克风调用

## 开发

见 [构建说明](BUILD.md)。使用 C/Win32 和 Canvas，桌面版与网页共用计时逻辑。当前版本已通过 316 项模拟检查；Windows 真机尚未验证，EXE 未做数字签名。

## 许可与注意事项

源码采用 [MIT](LICENSE)，图像、音频等素材的授权范围见 [素材说明](ASSETS.md)。本工具仅作提醒与计时，不提供医学诊断或治疗；如果练习不适，请停止。
