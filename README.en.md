# GangTieXia 2.1 · Call Edition

[中文](README.md) · [Online demo](https://lyq10086.github.io/gangtiexia-call/) · [Windows downloads](https://github.com/LYQ10086/gangtiexia-call/releases)

A playful desktop reminder for pelvic floor exercise. Schedule a simulated incoming call from the yellow mascot, answer it, and follow a 57-beat guided exercise session.

![Dashboard](screenshots/dashboard.png)

## Getting started

Download the Windows x64 ZIP from [Releases](https://github.com/LYQ10086/gangtiexia-call/releases), exit any older version from the system tray, extract the archive, and launch `GangTieXia.exe`. Configure reminder times or try a simulated call.

The [browser demo](https://lyq10086.github.io/gangtiexia-call/) requires an open page and may experience background timing delays. The Windows edition runs offline, supports system-tray operation, and has optional startup on login.

## Features

- Fixed daily times, custom minute-and-second intervals, one-off countdown
- Custom snooze, pause, weekdays and quiet hours
- Simulated calls with answer, hang-up and discreet mode
- 57-beat guided exercise and customizable exercise intervals
- Local exercise history, system tray and optional auto-start
- No sign-up, network dependency, microphone or camera required

![Exercise](screenshots/practice.png)

## Build and verification

Build on x86-64 Linux using GCC 14, GNU binutils with i386pep support, LLVM 19 shared library, Python 3 and Bash.

```sh
mkdir -p work dist
python3 pack.py
python3 make_demo.py
gcc -std=c11 -O2 -Wall -Wextra src/test.c -o work/test
./work/test
```

See [BUILD.md](BUILD.md) for architecture details. The supplied build passed 316 simulated checks. Real Windows device testing remains outstanding, and the executable is unsigned.

## License

Source code is MIT-licensed. See [LICENSE](LICENSE) and [asset notice](ASSETS.md) for the asset licensing scope. This application is a reminder and timer, not medical diagnosis or treatment. Stop exercising if you experience discomfort.
