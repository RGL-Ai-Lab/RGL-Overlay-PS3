# RGL Overlay for PS3

**v1.0 — Pro V4 / Compact 80% — hardware-validated on the RGL test console (2026-12-20)**

Native VSH performance overlay for PlayStation 3, integrated with webMAN MOD. No external computer is required once configured. The v1.0 binary is the exact build confirmed by the operator in Crysis 3; broader hardware and game qualification is ongoing.

## Download v1.0

| Variant | File | SHA-256 |
| --- | --- | --- |
| Pro V4 Compact 80% | [Download SPRX](downloads/RGL-Overlay-1.0-ProV4-80.sprx) | `a8b51540bc57b86902cf65adfe5ab860d9fc539cc9a646607b43e307cf79a7ee` |

[Manual installation, upgrade and rollback](INSTALL-1.0.md) · [Change log](CHANGELOG.md)

v1.0 is a native SPRX for manual integration. The archived 0.9.5 PKGs are not v1.0 installers. Do not mix builds or load two overlays simultaneously.

## Reset the benchmark in game

1. While playing, press PS to open the PlayStation system menu (including the in-game XMB).
2. Keep the menu open for at least 3 seconds; about 4 seconds is recommended.
3. Close the menu and return to the game.
4. FPS AVERAGE and FPS 1% LOW start accumulating again after the menu has remained closed for about 1.5 seconds. FPS CURRENT remains the normal live estimate. A brief menu visit does not intentionally trigger a reset.

No game-specific button combination is required for resetting. The existing optional webMAN L3+R3 visibility toggle remains separate.

## What's new in 1.0

- Dynamic, proportional layout using the current PAF drawing surface and a safe coordinate area, instead of extrapolating a fixed 16:9 canvas.
- A 10-second stable-mode gate after loading or changing XMB/game mode; benchmark warm-up overlaps this gate. Actual wall-clock startup also depends on VSH and the boot script.
- Native PS menu benchmark reset with a one-shot return delay.
- One active overlay instance; do not combine manual loading with automatic loading.
- Live CELL and RSX clocks and temperatures, GDDR3 clock, fan duty and FPS CURRENT / AVERAGE / 1% LOW estimates.
- FPS figures are based on PAF callback cadence, not independently verified RSX presentation counters. GDDR3 temperature repeats the RSX sensor. No clock or fan policy changes.

## Hardware validation

On the RGL Pro V4 physical PS3 (4.93 CEX / Cobra 8.5, webMAN MOD 1.47.50c), v1.0 was confirmed in XMB and Crysis 3. Logs show XMB surface 1920x1080, Crysis 3 surface 1280x1080 with a safe 1280x720 layout, completed UI draw and benchmark reset. 76 geometry model cases passed in host tests (SD, HD, anamorphic and packed surface models). These do not prove physical support for every display mode, including 3D. Gran Turismo 6 was previously validated with 0.9.5; its v1.0 retest and further game testing are pending. Other firmware, DEX and HEN remain unqualified.

The underlying widget ownership guard still limits abandoned UI generations to four; repeated transitions can require a clean restart. Back up your configuration. Never force-unload a live module. Hardware overhead has not been independently measured.

## Real console photographs

| Crysis 3 — earlier Compact beta | Gran Turismo 6 — v0.9.5 Standard |
| --- | --- |
| ![RGL Overlay running in Crysis 3 on a physical PS3](photos/crysis-3-earlier-beta.jpg) | ![RGL Overlay v0.9.5 running in Gran Turismo 6 on a second physical PS3](photos/gran-turismo-6-v095.jpg) |

Original photographs supplied by RGL AI Lab, captured on physical consoles (not RPCS3). Re-encoded to JPEG without location metadata. Displayed readings are unchanged. The Crysis 3 image shows an earlier development build; the GT6 image shows the corrected 0.9.5 layout.


## Archived 0.9.5 PKGs (previous public beta)

| Variant | PKG | SHA-256 |
| --- | --- | --- |
| Compact 80% | [Download PKG](downloads/RGL-Overlay-0.9.5-Compact-80-TEST.pkg) | `bc755f423e75cb9b858860f8d60f5daefbb67152f75c9bc803972fd8bdfcd210` |
| Standard 100% | [Download PKG](downloads/RGL-Overlay-0.9.5-Standard-100-TEST.pkg) | `d6639d183eac30ec7a1883e0361f88824dd6b558760cc6eef7e1c18343d1622c` |

These packages are retained for rollback/reference, not for upgrading to v1.0. Source packaging is in progress.

## Credits

RGL AI Lab; aldostools and webMAN MOD contributors; TheRouletteBoi and the original VshFpsCounter contributors; VirtualShell contributors; PS3DK and the graphics-library contributors. [webMAN MOD license](https://github.com/aldostools/webMAN-MOD/wiki/%E2%80%A2-License). This is an independent project, not an official Sony or webMAN release.


## Polski

**RGL Overlay 1.0 Pro V4** to natywna nakładka PS3 z dynamicznym dopasowaniem do powierzchni obrazu, 10-sekundową stabilizacją i resetem benchmarku z menu PS. Fizycznie potwierdzono działanie w Crysis 3; kolejne gry i tryby obrazu są w trakcie kwalifikacji.

**Reset:** podczas gry naciśnij PS, pozostaw menu otwarte około 4 sekund, zamknij je i wróć do gry. Po około 1,5 sekundy od zamknięcia menu średnia FPS i 1% LOW zaczynają gromadzić nowe próbki. FPS CURRENT pozostaje bieżącym oszacowaniem. Nie trzeba naciskać kombinacji przycisków używanych przez grę.

Wersja 1.0 jest dostępna jako SPRX, do ręcznej integracji według [instrukcji instalacji](INSTALL-1.0.md). Nie ładuj równocześnie wersji 0.9.5 i 1.0. Pakiety PKG 0.9.5 są archiwalne.