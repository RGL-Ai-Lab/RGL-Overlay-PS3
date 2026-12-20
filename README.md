# RGL Overlay for PS3

**v1.0.7 — Final / Universal Geometry + HDD — 2026-12-20**

Native VSH performance overlay for PlayStation 3, integrated with webMAN MOD. No external computer is required once configured. The final release is the exact SPRX deployed on the RGL physical Pro V4 test console.

## Download v1.0.7

| File | SHA-256 |
| --- | --- |
| [Final SPRX](downloads/RGL-Overlay-1.0.7-HDD.sprx) | `0bef5f84e6a47addbb32c2fffbac4182a74c2967ac511f2b3271f242d6f1a775` |
| [RGL source snapshot and host tests](downloads/RGL-Overlay-1.0.7-source.zip) | `fcd503c65bb656b8140c0a21e88f6b15f4ea0f1f750517b0dab6a647edaec9a7` |

[Installation, upgrade and rollback](INSTALL-1.0.7.md) · [Change log](CHANGELOG.md)

Manual SPRX integration; no new PKG installer is provided. Do not mix builds or load two overlays simultaneously. The source snapshot excludes third-party dependencies and is not a standalone reproducible build kit.

## Reset the benchmark in game

1. While playing, press PS to open the PlayStation system menu (including the in-game XMB).
2. Keep the menu open for at least 3 seconds; about 4 seconds is recommended.
3. Close the menu and return to the game.
4. FPS AVERAGE and FPS 1% LOW start accumulating again after the menu has remained closed for about 1.5 seconds. FPS CURRENT remains the normal live estimate. A brief menu visit does not intentionally trigger a reset.

No game-specific button combination is required for resetting. The existing optional webMAN L3+R3 visibility toggle remains separate.

## What's new in 1.0.7

- Automatic top-left anchoring and proportional scaling using native PAF geometry, with safe fallback domains for SD, HD, anamorphic/scaled Full HD, sub-HD and packed surfaces.
- Native deletion callbacks and membership checks retire and recreate verified widget generations across XMB/game transitions, without the previous four-generation cap. Unknown ownership fails closed.
- Stable 10-second mode gate with overlapping benchmark warm-up.
- Native PS menu reset for FPS AVERAGE and FPS 1% LOW; FPS CURRENT remains the live estimate.
- HDD row below FPS 1% LOW: total filesystem capacity in green, slash, available space in yellow, shared GiB unit. Read-only /dev_hdd0 query every 30 seconds in the diagnostics worker, not the render callback; unavailable values show N/A.
- Live CELL and RSX clocks and temperatures, GDDR3 clock, fan duty and FPS CURRENT / AVERAGE / 1% LOW estimates. GDDR3 temperature repeats the RSX sensor.
- Single active native SPRX. No clock, fan or HDD policy modifications.
- Extended geometry diagnostics report PAF surface, native viewport, layout domain and mode ID when available.

## Hardware validation and scope

RGL Pro V4 physical PS3 (4.93 CEX / Cobra 8.5 / webMAN MOD 1.47.50c). The operator accepted universal geometry in the tested game set, including the previously problematic Gran Turismo 6 and Metal Gear Solid 4 families. Logs established 1920x1080, 1440x1080, 1600x1080, 1280x1080 and 1280x720 PAF surfaces during development. For the final 1.0.7 binary, logs confirm XMB and 720p in-game rendering, native widget retirement, HDD readout and benchmark reset. 10,788 host geometry cases, 10,000 simulated verified ownership cycles and timing, reset, HDD and calibration unit tests passed.

The geometry model covers documented PS3 video-mode families, but SD, interlace, stereoscopic 3D and DualView/SimulView have not all been physically qualified. On the RGL console the optional video-mode ID query returned 0; native viewport and fallback geometry remain operational. FPS is an estimate based on PAF callback cadence, not an independently measured RSX presentation counter. Other firmware, DEX and HEN remain unqualified; hardware overhead is not independently measured. Back up the configuration; do not force-unload a live module.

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

These packages are retained for rollback/reference, not for upgrading to v1.0.7. The earlier [v1.0 SPRX](downloads/RGL-Overlay-1.0-ProV4-80.sprx) and [v1.0 instructions](INSTALL-1.0.md) remain available for reference.

## Credits

RGL AI Lab; aldostools and webMAN MOD contributors; TheRouletteBoi and the original VshFpsCounter contributors; VirtualShell contributors; PS3DK and the graphics-library contributors. [webMAN MOD license](https://github.com/aldostools/webMAN-MOD/wiki/%E2%80%A2-License). This is an independent project, not an official Sony or webMAN release.


## Polski

**RGL Overlay 1.0.7 Final** — natywna nakładka PS3: automatyczne skalowanie do lewego górnego rogu, odtwarzanie po przejściu między XMB i grą, statystyki FPS, zegary, temperatury, wentylator oraz pojemność i wolne miejsce HDD. Wiersz HDD: pojemność (zielony) / wolne miejsce (żółty), w GiB. Odczyt co 30 sekund.

**Reset 1% LOW:** podczas gry naciśnij PS, pozostaw menu otwarte około 4 sekund (minimum 3), zamknij je i wróć do gry. Po około 1,5 sekundy średnia FPS i 1% LOW zaczną gromadzić nowe próbki. FPS CURRENT pozostaje bieżącym oszacowaniem. Krótka wizyta w menu nie powinna resetować benchmarku. Opcjonalny L3+R3 służy wyłącznie do widoczności nakładki.

Wersja finalna jest dostępna jako [SPRX](downloads/RGL-Overlay-1.0.7-HDD.sprx), do ręcznej integracji według [instrukcji instalacji](INSTALL-1.0.7.md). Nie ładuj równocześnie dwóch wersji. Testy na fizycznej konsoli potwierdziły działanie w badanych grach i trybach; wszystkie tryby 3D/SD i inne firmware nie zostały osobno zweryfikowane.
