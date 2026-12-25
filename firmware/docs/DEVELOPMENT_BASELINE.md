# Firmware Development Baseline

**Initial hardware target:** LilyGO T-A7670X-S3 Standard  
**Framework:** Arduino (C++)  
**Build system:** PlatformIO  
**Current stage:** Stage 0 — build, upload, and boot validation  
**Status:** Initial diagnostic skeleton; compile and hardware validation pending.

## Build environment

PlatformIO environments are named after the firmware validation stage, not the hardware model. The hardware target is defined separately by the Board ID.

Current Stage 0 environment:

- Environment: `stage-0`
- Hardware target: LilyGO T-A7670X-S3 Standard
- Platform: `espressif32@6.12.0`
- Board ID: `esp32-s3-wroom-1-n16r2`
- Framework: `arduino`
- USB CDC on boot: enabled
- Serial monitor: 115200 baud

The exact physical module marking and revision must be checked before flashing. Do not substitute the T-A7670X (non-S3), T-Call-A7670X, or another Standard-series modem variant.

## Current firmware scope

The first firmware stage is deliberately limited to:

1. Safe initialization of the K1 relay command GPIO (GPIO21 LOW).
2. Reading IGNITION and BYPASS starter-feed optocoupler outputs.
3. Reading the four active-low keypad inputs.
4. Non-blocking input debounce and serial state reporting.
5. A periodic serial heartbeat.

No modem, GNSS, fingerprint, RTC, TFT, buzzer, IMU, MQTT, backend, or access-control operation is initialized yet.

## Relay safety

- GPIO21 is driven LOW before being configured as OUTPUT.
- The diagnostic application has no code path that commands GPIO21 HIGH.
- The hardware pull-down remains the primary reset-time safeguard.
- Do not connect the starter relay circuit for initial firmware diagnostics.
- Keep the OEM starter relay coil path isolated and disconnected during first boot validation where practical.

## Input semantics

- GPIO1: active LOW means ignition sensing is active.
- GPIO41: active LOW means STARTER_NO is electrically live. It is **not** a direct key START request.
- GPIO38/39/40/47: active LOW keypad buttons with internal pull-ups enabled.
- Input debounce is performed without blocking the main loop.

## Verification still required

- Confirm the physical LilyGO module is the T-A7670X-S3 Standard variant and check its PCB revision.
- Run a PlatformIO build on the development computer using `stage-0`.
- Verify USB CDC serial enumeration and 115200 baud output.
- Verify GPIO readings against measured logic-level voltages on the assembled carrier.
- Confirm GPIO21 remains LOW during reset, boot, and normal diagnostic operation.
- Reconcile pin mapping against the exact module schematic and carrier-board revision.

A successful compile does not constitute electrical or vehicle-level validation.
