# RGL Overlay for PS3

**v0.9.5 — hardware-tested public beta**

A compact native VSH performance overlay for PlayStation 3, integrated with webMAN MOD. Two sizes: Standard (100%) and Compact (80%). No PC or external server is required after installation.

![Illustrated comparison of the two overlay sizes](overlay-preview.svg)

*Illustration of the design, not a screenshot or measured benchmark.*

## Real console photographs

| Crysis 3 — earlier Compact beta | Gran Turismo 6 — v0.9.5 Standard |
| --- | --- |
| ![RGL Overlay running in Crysis 3 on a physical PS3](photos/crysis-3-earlier-beta.jpg) | ![RGL Overlay v0.9.5 running in Gran Turismo 6 on a second physical PS3](photos/gran-turismo-6-v095.jpg) |

Original photographs supplied by RGL AI Lab, captured on physical consoles (not RPCS3). Re-encoded to JPEG without location metadata. Displayed readings are unchanged. The Crysis 3 image shows an earlier development build; the GT6 image shows the corrected 0.9.5 layout.

## Hardware validation

The project has been tested on two physical PS3 consoles with 4.93 CEX / Cobra 8.5, webMAN MOD 1.47.48q Full and 1.47.50c. Installer and autonomous startup were verified on the second console. The 0.9.5 Standard build corrected viewport scaling in Gran Turismo 6; the Compact build was also compiled and deployed in the first console's custom staging configuration. The earlier overlay was demonstrated in Crysis 3. Other firmware, DEX and HEN are unqualified.

## Features

- Live CELL and RSX clocks and temperatures, GDDR3 clock, fan duty.
- Current, average and 1% low FPS **estimates from PAF callback cadence**, not independently verified RSX presentation counters.
- GDDR3 temperature repeats the RSX sensor; it is not an independent memory temperature.
- No changes to clocks or fan policy.
- Unified HD scaling, XMB and in-game layout, native L3+R3 integration.
- Public default FPS calibration: 0%.

## Installation

1. Choose one PKG (80% or 100%); install via Package Manager.
2. Launch RGL Overlay Setup once, confirm with X, then restart.
3. Keep webMAN FPS COUNT enabled. Allow approximately 30 seconds in stable XMB after loading.
4. Hold **L3 + R3 together a little longer than the stock overlay (around two seconds)**, then release both. Actual response depends on webMAN polling and the stable-mode gate.
5. The shortcut hides/shows a resident plugin. It does not force-unload it.

Setup backs up configuration and preserves the original webMAN overlay files. Existing custom shortcuts or startup conflicts require manual review. Updating and switching size require running Setup again and restarting. The removal option is not yet qualified on physical hardware.

> **Beta warning:** This is experimental system software. It can cause UI errors, freezes or require a restart. The widget lifecycle currently has a bounded four-generation limit; repeated XMB/game transitions may make the overlay disappear. Back up your configuration. Do not force-unload a live module. Hardware overhead has not been measured. A stable release is not claimed.

## Package status

Choose one of the following packages. Both use the same application ID; installing the other variant and running Setup updates the existing overlay after restart.

| Variant | PKG | SHA-256 |
| --- | --- | --- |
| Compact 80% | [Download PKG](https://github.com/RGL-Ai-Lab/RGL-Overlay-PS3/raw/refs/heads/main/downloads/RGL-Overlay-0.9.5-Compact-80-TEST.pkg) | `bc755f423e75cb9b858860f8d60f5daefbb67152f75c9bc803972fd8bdfcd210` |
| Standard 100% | [Download PKG](https://github.com/RGL-Ai-Lab/RGL-Overlay-PS3/raw/refs/heads/main/downloads/RGL-Overlay-0.9.5-Standard-100-TEST.pkg) | `d6639d183eac30ec7a1883e0361f88824dd6b558760cc6eef7e1c18343d1622c` |

Both downloads are public beta builds, not a stable release. Source packaging is in progress.

## Credits

RGL AI Lab; aldostools and webMAN MOD contributors; TheRouletteBoi and the original VshFpsCounter contributors; VirtualShell contributors; PS3DK and the graphics-library contributors. [webMAN MOD license](https://github.com/aldostools/webMAN-MOD/wiki/%E2%80%A2-License). This is an independent project, not an official Sony or webMAN release.

## Polski

RGL Overlay to natywna nakładka PS3, sprawdzana na dwóch fizycznych konsolach. Odczytuje zegary i temperatury, obroty wentylatora oraz przybliżone FPS (PAF). Warianty 80% i 100%. Po jednorazowej instalacji i restarcie ma działać autonomicznie. L3+R3 należy przytrzymać dłużej niż w standardowej nakładce, około dwóch sekund. Temperatura GDDR3 powiela RSX. Wersja beta może powodować zawieszenia i wymagać restartu; nie wymuszaj wyładowania modułu. Oba pliki PKG są dostępne w tabeli powyżej. Źródła są przygotowywane do publikacji.
