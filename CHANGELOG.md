# Change log

## 1.0.7 Final — 2026-12-20

- 1.0.1–1.0.3: native lifecycle work; remove four-generation cap, add delete notifications, verify native ownership and safely recreate widget groups.
- 1.0.4–1.0.6: correct scaled Full HD placement for GT6/MGS4; generalized viewport-aware geometry, SD/HD/sub-HD and packed mode models, native viewport diagnostics and fallback.
- 1.0.7: add HDD capacity (green) / free space (yellow) below FPS 1% LOW; GiB values updated by the diagnostics worker every 30 seconds.
- Preserve PS-menu reset of average and 1% LOW: hold menu open at least 3 seconds, close and allow approximately 1.5 seconds.
- Hardware: operator accepted tested game geometry; final SPRX logs confirm XMB, 720p in-game drawing, HDD readout, native generation retirement and stats reset.
- Host: 10,788 geometry cases, 10,000 simulated verified ownership cycles and timing, reset, calibration and HDD unit tests passed. 3D/SD/interlaced/other firmware not fully physically qualified.
- Final manual SPRX, SHA-256 and RGL-specific source/test snapshot. Earlier builds remain archived.

## 1.0 — 2026-12-20

- Pro V4 Compact 80% release of the exact hardware-qualified binary.
- Dynamic proportional viewport with safe overlap for narrow/anamorphic surfaces.
- 10-second mode stability gate with overlapping benchmark warm-up.
- PS-menu benchmark reset: open at least 3 seconds, close for about 1.5 seconds; then reset Average FPS and 1% LOW.
- Single-instance autostart configuration; no parallel overlay loading.
- Confirmed in Crysis 3 on physical PS3: PAF 1280x1080, layout 1280x720, successful drawing and reset. XMB 1920x1080. Additional game qualification pending.
- 76 host geometry cases, reset and timing tests passed. No blanket hardware compatibility claim.
- Manual SPRX release; 0.9.5 installers remain archived.

## 0.9.5

Hardware-tested public beta with 80% and 100% packages, unified HD layout, clocks, temperatures, fan and estimated FPS. See earlier commits for documentation.
