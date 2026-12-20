ControllerVibe 1.1.1
Extract the switch and atmosphere folders onto the SD root and reboot into
Atmosphere. Open ControllerVibe in Tesla. Background should show Ready.
The helper waits idle after boot until you use Minus in ControllerVibe.

Menu controls
ZL or D-pad Left reduces intensity by 5%. ZR or D-pad Right raises it by 5%.
Hold to repeat after 320 ms, then every 90 ms. Up and Down navigate.
A toggles options or cycles Intensity from 0 to 100% in 5% steps.
Plus or B hides the overlay with feedback running. Reopen via the overlay combo.
Tap Minus to transfer feedback to the helper and open ovlmenu.ovl.
You can now use other overlays. Reopen ControllerVibe to take control back.
Hold Minus 0.7 seconds or choose Stop and exit to stop feedback.
If Background says Offline, Minus hides instead when feedback is enabled.
Check that the helper is installed and reboot. Controls only apply in the menu.

Under Controllers, turn off Attached Joy-Cons to exclude the handheld pair.
Player 1 through Player 8 track controller slots, not hardware serial numbers.
All are on by default. To target one pad, leave only its slot on. Test pulses,
intensity previews and background feedback use the same selection. This does
not mute a game's own vibration. No target means no selected pad is connected.

Settings are stored in config/ControllerVibe/settings.txt. Group switches
preserve individual toggles. Stick clicks are buttons. Stick movement triggers
continuous softer feedback. Presses trigger 55 ms pulses. System vibration
must be enabled. Game rumble may overlap. Continuous rumble uses more power.
To disable the helper remove atmosphere/contents/4200000043564201/flags/boot2.flag
and reboot. To remove it completely delete only that title folder and the
ControllerVibe.ovl file. This release needs physical testing on your setup.

Build with devkitPro devkitA64 and libnx in a path without spaces.
Run make and make -C worker. Install worker/cvibe.nsp as exefs.nsp in the
title folder above and create flags/boot2.flag. Compile test.cpp with C++17.
Based on WerWolv/Tesla-Template and libtesla e06d425 (GPLv2). The modified
header supports background polling and clears stale input on opening.
