# xpad360-poweroff

A tiny Windows utility that turns off a wireless Xbox 360 controller when you hold the Guide button, the way the console does.

Windows has no such feature out of the box: the controller stays on until its batteries run out or you remove them. This tool fills the gap.

## Features

- Hold the Guide button for a configurable time to power off the controller
- Supports all four XInput slots at once
- Runs quietly in the system tray (Exit from the context menu)
- Low overhead: connected controllers are polled often, empty slots are not polled at all
- Zero idle cost: with no controllers connected the program does no work at all
- Detects newly connected controllers through device arrival notifications
- Single instance only
- Restores its tray icon after Explorer restarts

## How it works

The program loads the system `xinput1_4.dll` (falling back to `xinput1_3.dll`) and resolves two **undocumented** exports by ordinal:

| Ordinal | Function                    | Purpose                                                  |
|---------|-----------------------------|----------------------------------------------------------|
| 100     | `XInputGetStateEx`          | Like `XInputGetState`, but also reports the Guide button |
| 103     | `XInputPowerOffController`  | Turns off a wireless controller by user index            |

Each controller slot has its own timer-queue timers: a periodic poll timer and a one-shot hold timer that fires after the Guide button has been held long enough.

Polling only runs while a controller is connected. A slot with no controller is not polled at all; when Windows reports that a new device has arrived, the program rescans the slots and starts polling the ones that became active. When a controller disconnects, polling for its slot stops again.

## Requirements

- Windows 7 or later (Windows 10/11 recommended)
- Xbox 360 wireless controller with a wireless receiver
- A C++20 compiler (MSVC from Visual Studio 2022 recommended) to build from source

## Building

```
git clone https://github.com/krisaryevich/xpad360-poweroff.git
cd xpad360-poweroff
```

Open the project in Visual Studio, or configure and build with CMake:

```
cmake -S . -B build
cmake --build build --config Release
```

## Usage

1. Run `xpad360-poweroff.exe`. A controller icon appears in the system tray.
2. Hold the Guide button on a connected controller until it turns off.
3. Right-click the tray icon and choose **Exit** to close the program.

Tip: Xbox Game Bar also reacts to the Guide button on Windows 10/11. If it gets in the way, disable it in Windows settings.

## License

MIT License.

## Disclaimer

This project is not affiliated with or endorsed by Microsoft. Xbox and Xbox 360 are trademarks of Microsoft Corporation.