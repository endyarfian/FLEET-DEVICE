# Stage 1 — ST7789 inversion visual confirmation

- Date: 2026-12-26
- Result: COLOR CONSISTENCY PASS BY OPERATOR CONFIRMATION
- Overall Stage 1 physical qualification: PENDING
- Repository: `endyarfian/FLEET-DEVICE`

## Context

The previous test showed complementary colors on the two supported TFT panels:
- ILI9341: red, green, blue, white, yellow, cyan.
- ST7789: cyan, magenta, yellow, black, blue, red.

The firmware was changed in `firmware/include/config/display_config.hpp` from `ST7789_IPS = true` to `ST7789_IPS = false`, leaving ILI9341 and the RGB565 color-bar test pattern unchanged.

## Operator confirmation

After applying the revision, the operator reported: “sudah seragam warnanya” — the colors are now uniform between the panels.

This is accepted as operator confirmation that the specific color inversion discrepancy has been corrected.

## Evidence boundary

Confirmed:
- Operator reports matching/consistent colors between ST7789 and ILI9341 after the inversion-profile change.

Not independently evidenced by this short confirmation:
- Exact six-bar order on both modules.
- White-text-on-black-background polarity on both modules.
- Rotation, offsets, clipping and all four corner markers.
- Serial controller identification and successful driver initialization in this exact build.
- Ten-minute uninterrupted soak.
- SPI frequency margin.
- GPIO37 backlight current and electrical margin.

## Current configuration decision

Keep `display::ST7789_IPS = false`. Do not add extra inversion commands or change RGB/BGR ordering without new evidence. No additional firmware or hardware change was made for this confirmation.

## Remaining Stage 1 checks

1. Confirm white text on black on both panels.
2. Confirm six color bars, corner markers, orientation, offsets and clipping.
3. Capture serial identification and driver initialization for each module.
4. Perform a ten-minute uninterrupted soak.
5. Qualify GPIO37 backlight loading/current and SPI operating margin.

## Safety

- GPIO21 / RELAY_CTRL remains forced LOW/OFF.
- OEM starter relay path remains disconnected.
- GPIO37 is driven HIGH by the current diagnostic firmware. Direct-drive current/electrical margin remain unqualified. Stop if abnormal heating, current, 3V3 sag, smell or instability occurs.

## Verification status

- ST7789 inversion correction: operator-confirmed color consistency PASS.
- Full Stage 1 physical qualification: PENDING.
