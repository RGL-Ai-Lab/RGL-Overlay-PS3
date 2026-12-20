# Installation / installation manuelle — RGL Overlay 1.0

This is the hardware-tested Pro V4 native SPRX, not a PKG installer. For experienced CFW/Cobra/webMAN MOD users. Physical confirmation currently covers the RGL Pro V4 test system (4.93 CEX / Cobra 8.5 / webMAN 1.47.50c).

## Upgrade / first installation

1. Back up autoexec.bat, boot_plugins.txt, the existing overlay files and any custom L3+R3 script. Work in XMB, never unload a live overlay during a game.
2. Transfer [RGL-Overlay-1.0-ProV4-80.sprx](downloads/RGL-Overlay-1.0-ProV4-80.sprx) to the console using FTP. Verify SHA-256 before use: `a8b51540bc57b86902cf65adfe5ab860d9fc539cc9a646607b43e307cf79a7ee`.
3. Create the directory `/dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/` if needed and place the file there. This path is required by the existing build's configuration and log paths.
4. Inspect both `/dev_hdd0/autoexec.bat` and `/dev_hdd0/tmp/wm_res/autoexec.bat` (where present), and boot_plugins.txt. Remove or replace only old RGL overlay loading directives; preserve unrelated lines. Do not leave an old PKG overlay, stock FPS overlay or a second SPRX loading path active. Do not add a second autoexec invocation.
5. For webMAN autoexec, use exactly one RGL load block in the effective boot script, after XMB is ready, without an extra delay. If preserving other boot tasks, keep the overlay block in its own called script or at the end so abort does not skip those tasks. Example:

```text
wait xmb
abort if not xmb
abort if L1
abort if not exist /dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/RGL-Overlay-1.0-ProV4-80.sprx
/loadprx_ps3?slot=0&prx=/dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/RGL-Overlay-1.0-ProV4-80.sprx
```

6. Reboot. Check webMAN's VSH plugin list after autostart finishes: exactly one VshFpsCounter entry should point to the 1.0 file. Allow the 10-second stable-mode gate; do not manually load the module again. If boot fails or the overlay is invisible, restore the backed-up boot scripts, then restart. Do not force-unload live VSH modules.
7. Optional visibility toggle: if you already use the RGL custom L3+R3 script, preserve it. For manual integration only, after backing up any existing custom combo and resolving conflicts, the RGL marker is:

```text
logfile /dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/benchmark.toggle
log RGL
beep1
```

The optional script path is `/dev_hdd0/tmp/wm_combo/wm_custom_l3_r3`. Do not overwrite another custom script without reviewing it. The toggle is not required for benchmark reset. Do not invoke the stock FPS overlay loader in parallel.

## Reset

Open the PS menu during the game for at least three seconds (four recommended). Close it and return to the game. A reset occurs once the menu stays closed for about 1.5 seconds. The log `/dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/overlay095pro-dynamic.log` records `STATS_ONLY_RESET_APPLIED`. The historical internal log filename is intentionally retained to keep the tested binary identical.

Optional calibration uses `fps_calibration_ppm.txt` in the same folder; default without that file is 0 correction. FPS is an estimate based on PAF callback cadence.

## Rollback

Restore the backed-up configuration and previous overlay file selection, then reboot. Verify there is only one resident overlay. Do not unload the active plugin by force. Archive packages are available from the README.

## Known qualification limits

The release is physically confirmed on the RGL test system, not all games, firmware or video formats. Repeated XMB/game transitions can exhaust the four-generation widget ownership guard. Restart if this occurs. A new universal v1.0 PKG installer is not included.
