# Stage 1 — Immutable Report Index

This index is the navigation layer for the dated Stage 1 evidence. Reports are intentionally retained as immutable historical records; do not rewrite earlier observations to make them appear as if they were produced after the final acceptance.

## Current authoritative result

- **[REPORT-2026-12-26-physical-display-acceptance.md](REPORT-2026-12-26-physical-display-acceptance.md)** — authoritative functional acceptance: ST7789 and ILI9341 both pass operator-confirmed visual checks and 10-minute stability. Backlight current measurement was waived. GPIO37 electrical margin and SPI margin remain unqualified.

## Chronological development history

### A. Initial hardware assumptions and physical interface

- [REPORT-2026-12-26-provisional-electrical-assumptions.md](REPORT-2026-12-26-provisional-electrical-assumptions.md) — provisional 3.3 V and interface assumptions where module specifications were unavailable.
- [REPORT-2026-12-26-tft-connector-confirmation.md](REPORT-2026-12-26-tft-connector-confirmation.md) — operator-confirmed module connector order and carrier mapping.
- [REPORT-2026-12-26-backlight-design-decision.md](REPORT-2026-12-26-backlight-design-decision.md) — selected interpretation and design decision for the single LED/backlight pin.
- [REPORT-2026-12-26-gpio37-direct-backlight-clarification.md](REPORT-2026-12-26-gpio37-direct-backlight-clarification.md) — clarification of direct GPIO37 connection and its qualification boundary.
- [REPORT-2026-12-26-gpio37-backlight-firmware.md](REPORT-2026-12-26-gpio37-backlight-firmware.md) — firmware-side backlight diagnostic change.

### B. SPI and controller identification diagnostics

- [REPORT-2026-12-26-spi-raw-diagnostic.md](REPORT-2026-12-26-spi-raw-diagnostic.md) — initial raw SPI diagnostic evidence.
- [REPORT-2026-12-26-spi-register-read-matrix.md](REPORT-2026-12-26-spi-register-read-matrix.md) — focused register-read matrix and interpretation limits.
- [REPORT-2026-12-26-indexed-controller-id-followup.md](REPORT-2026-12-26-indexed-controller-id-followup.md) — indexed ILI9341 ID probing and ST7789 RDID probing.
- [REPORT-2026-12-26-controller-signature-confirmation.md](REPORT-2026-12-26-controller-signature-confirmation.md) — exact operator-confirmed signatures and strict matching behavior.

### C. Driver initialization, rendering and visual correction

- [REPORT-2026-12-26-runtime-auto-detect-implementation.md](REPORT-2026-12-26-runtime-auto-detect-implementation.md) — runtime auto-detection implementation.
- [REPORT-2026-12-26-runtime-driver-init.md](REPORT-2026-12-26-runtime-driver-init.md) — controller-specific driver initialization.
- [REPORT-2026-12-26-st7789-physical-bringup.md](REPORT-2026-12-26-st7789-physical-bringup.md) — initial ST7789 physical bring-up.
- [REPORT-2026-12-26-st7789-inversion-correction.md](REPORT-2026-12-26-st7789-inversion-correction.md) — controlled ST7789 inversion-profile correction.
- [REPORT-2026-12-26-st7789-inversion-visual-confirmation.md](REPORT-2026-12-26-st7789-inversion-visual-confirmation.md) — operator visual confirmation after the inversion correction.

### D. Build regression and recovery history

- [REPORT-2026-12-26-build-failure-and-fix.md](REPORT-2026-12-26-build-failure-and-fix.md) — initial build failure and corrective investigation.
- [REPORT-2026-12-26-second-build-attempt.md](REPORT-2026-12-26-second-build-attempt.md) — second build attempt.
- [REPORT-2026-12-26-third-build-attempt-and-fix.md](REPORT-2026-12-26-third-build-attempt-and-fix.md) — third build attempt and dependency correction.
- [REPORT-2026-12-26-fourth-build-attempt-and-fix.md](REPORT-2026-12-26-fourth-build-attempt-and-fix.md) — fourth build attempt and correction.
- [REPORT-2026-12-26-fifth-build-results-and-stage0-fix.md](REPORT-2026-12-26-fifth-build-results-and-stage0-fix.md) — successful Stage 1 profile builds and Stage 0 source-filter correction.
- [REPORT-2026-12-26-five-repeat-boot-diagnostics.md](REPORT-2026-12-26-five-repeat-boot-diagnostics.md) — repeated boot diagnostic observations.

### E. Progress snapshots and current test form

- [REPORT-2026-12-26-progress.md](REPORT-2026-12-26-progress.md) — intermediate progress snapshot; superseded as current status by the physical acceptance report.
- [TEST_REPORT_TEMPLATE.md](TEST_REPORT_TEMPLATE.md) — reusable template for a future retest or regression record.

## Reading rules

1. Use the physical acceptance report for the final Stage 1 functional result.
2. Use the individual dated reports to understand what was known and changed at that point in time.
3. A historical **PENDING** status is not a current blocker if a later report explicitly closes that test.
4. A later functional PASS does not retroactively establish unmeasured electrical properties.
5. Do not delete or edit historical reports merely to remove outdated status text. Add a new dated report if new test evidence changes the result.
