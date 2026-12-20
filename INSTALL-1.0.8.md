# Installation — RGL Overlay 1.0.8 Final

The hardware-tested Pro V4 native SPRX is now also bundled in a standalone PKG installer. The renderer is physically qualified on the RGL test configuration; fresh PKG setup/reboot is host-tested only. Physical confirmation currently covers the RGL Pro V4 test system (4.93 CEX / Cobra 8.5 / webMAN 1.47.50c).

## Easy installation (PKG)

1. Download [RGL-Overlay-1.0.8-Final.pkg](downloads/RGL-Overlay-1.0.8-Final.pkg). SHA-256: `639a92c563a1322c3fd6203b41eafbcf9ef85a0fa84096734ff84534262e3ad6`.
2. Copy to FAT32 USB and install through Package Manager in XMB on compatible CFW/Cobra/webMAN MOD Full. No old PKG or FTP required.
3. Launch **RGL Overlay 1.0.8 Final** from XMB and press X to install/update. It checks the bundled SPRX, backs up affected files, creates autostart and optional visibility combo, and refuses conflicting configurations it cannot safely migrate. An unrelated L3+R3 custom shortcut is preserved.
4. Only after a success message, exit and restart PS3. Do not force-unload a live overlay. Allow the stable-mode gate. If STOP appears, do not restart on a transaction error until the backup has been reviewed.
5. The installer does not change clock, fan or HDD policies. Backup files and transaction records are retained in `/dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/installer108-transaction*`. The PKG setup path has passed host tests but is not yet physically qualified on a fresh console. Manual SPRX installation remains available.

## Manual SPRX upgrade / first installation

1. Back up autoexec.bat, boot_plugins.txt, the existing overlay files and any custom L3+R3 script. Work in XMB, never unload a live overlay during a game.
2. Transfer [RGL-Overlay-1.0.8-Game-Time.sprx](downloads/RGL-Overlay-1.0.8-Game-Time.sprx) to the console using FTP. Verify SHA-256 before use: `adf3a083435982a095e1d5f6ff6299c36ad7e34a63f27b81648d6de4a482697a`.
3. Create the directory `/dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/` if needed and place the file there. This path is required by the existing build's configuration and log paths.
4. Inspect both `/dev_hdd0/autoexec.bat` and `/dev_hdd0/tmp/wm_res/autoexec.bat` (where present), and boot_plugins.txt. Remove or replace only old RGL overlay loading directives; preserve unrelated lines. Do not leave an old PKG overlay, stock FPS overlay or a second SPRX loading path active. Do not add a second autoexec invocation.
5. For webMAN autoexec, use exactly one RGL load block in the effective boot script, after XMB is ready, without an extra delay. If preserving other boot tasks, keep the overlay block in its own called script or at the end so abort does not skip those tasks. Example:

```text
wait xmb
abort if not xmb
abort if L1
abort if not exist /dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/RGL-Overlay-1.0.8-Game-Time.sprx
/loadprx_ps3?slot=0&prx=/dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/RGL-Overlay-1.0.8-Game-Time.sprx
```

6. Reboot. Check webMAN's VSH plugin list after autostart finishes: exactly one VshFpsCounter entry should point to the 1.0.8 file. Allow the 10-second stable-mode gate; do not manually load the module again. If boot fails or the overlay is invisible, restore the backed-up boot scripts, then restart. Do not force-unload live VSH modules.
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

## GAME TIME

The green HH:MM:SS counter below HDD measures elapsed time since entering game mode, including pauses and the in-game PS menu. Resetting FPS AVERAGE and 1% LOW does not reset GAME TIME. Hiding the overlay or changing geometry does not reset it. Returning to the main XMB for at least two seconds ends the session and resets the counter; launching another game starts a new session. Restarting the plugin or console also starts a new measurement. The diagnostic log records GAME_TIME_START, GAME_TIME_END and GAME_TIME_AT_FPS_RESET.

## Rollback

Restore the backed-up configuration and previous overlay file selection, then reboot. Verify there is only one resident overlay. Do not unload the active plugin by force. Archive packages are available from the README.

## HDD display and qualification limits

The HDD row shows total filesystem capacity / available space (GiB), green / yellow. Read-only polling every 30 seconds. N/A means the query did not return valid values. No storage settings are changed.

The previous four-generation cap is removed; native widget lifetime is monitored and verified generations can be recreated. Unknown ownership fails closed. If the overlay does not recover, return to XMB and restart safely. The release is confirmed on the RGL test system, not all firmware or display modes. No universal PKG installer is included.
