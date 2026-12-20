# ControllerVibe

Add vibration to stick movement, D-pad directions and button presses on Nintendo Switch. Choose which inputs and controllers trigger feedback, adjust the intensity, and keep vibration running while using other Tesla overlays.

## Install

1. Set up Atmosphère, a Tesla-compatible overlay loader and Tesla Menu. Enable controller vibration in System Settings.
2. Download **ControllerVibe-1.1.1.zip** from [Releases](https://github.com/Zumoly/ControllerVibe/releases/latest). Extract the `switch` and `atmosphere` folders to the SD card root.
3. Reboot into Atmosphère. Open ControllerVibe in Tesla and check that **Background** shows **Ready**. Select **Test vibration**.

The helper starts idle. Open ControllerVibe once after each reboot to start feedback.

## Controls

| In the menu | Action |
| --- | --- |
| ZL or D-pad Left | Decrease intensity by 5%. Hold to repeat. |
| ZR or D-pad Right | Increase intensity by 5%. Hold to repeat. |
| A | Toggle an option or cycle the intensity |
| Plus or B | Hide ControllerVibe and keep feedback active |
| Tap Minus | Return to Tesla Menu and transfer feedback to the background helper |
| Hold Minus for 0.7 seconds | Stop feedback and exit |

If Background shows Offline, tapping Minus hides the overlay when feedback is enabled. Check the installation and reboot.

Under **Controllers**, turn off **Attached Joy-Cons** to exclude the handheld pair. Player 1–8 follow the assigned controller slots. All targets start enabled. These settings affect ControllerVibe feedback only. Games can still generate their own rumble.

See [README.txt](README.txt) for settings, troubleshooting and removal. The helper lives under `atmosphere/contents/4200000043564201/`.

## Build and test

Use devkitPro with devkitA64 and libnx in a path without spaces. Run `make` for the overlay and `make -C worker` for the background module. Install `worker/cvibe.nsp` as `exefs.nsp` in the helper folder and create `flags/boot2.flag` there.

Run the host tests with a C++17 compiler.

```sh
g++ -std=c++17 test.cpp -o input-test && ./input-test
g++ -std=c++17 -Itests tests/routing.cpp -o routing-test && ./routing-test
```

## Credits

Based on [Tesla-Template](https://github.com/WerWolv/Tesla-Template) and [libtesla](https://github.com/WerWolv/libtesla/tree/e06d42503dd0717253c77734bd46f3c1addc3f9e). The bundled header adds background polling and clears pending input when the menu opens. See [LICENSE](LICENSE) and the [libtesla license](libs/libtesla/LICENSE).
