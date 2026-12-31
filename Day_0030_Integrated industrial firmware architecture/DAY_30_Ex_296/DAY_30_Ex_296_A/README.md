# Day30 — C Programming Mastery

Each exercise is a complete runnable program with the accompanying shared header/module. Keep assertions enabled. Host simulation only. Run `sh verify.sh` from this directory.

- 287: Validated configuration and transactional commit
- 288: Checked ADC-to-temperature conversion
- 289: Fresh measurement cache with injected time
- 290: Bounded command decoding and typed dispatch
- 291: Explicit restart policy and output permission
- 292: Portable telemetry frame with integrity check
- 293: Backpressure-aware transmit mailbox
- 294: Budgeted cooperative event scheduling
- 295: Scenario-driven integration verification
- 296: Capstone: Integrated temperature monitoring node

## Requirements and implementation notes

- 287: Validate period 10–1000 ms, freshness >= period and <= 5000 ms, limit 0–1250 in tenths of a degree. Commit only valid candidates.
- 288: Simulate an ideal linear temperature sensor: ADC 0–4095 maps to -40.0–125.0 degrees C. Reject out-of-range readings; use integer rounding. This is not a real thermistor transfer function.
- 289: Use an injected clock to cache readings; reject at or beyond the freshness limit, including rollover.
- 290: Decode exact bounded START, STOP, RESET commands, then dispatch typed commands. Reject malformed or unknown commands.
- 291: Latch unsafe conditions; require a safe RESET followed by a new START command.
- 292: Serialize six bytes: AA, version 01, biased temperature (temperature in tenths + 400) big endian, alarm, modulo-256 sum. Validate structure and integrity. The checksum is not cryptographic.
- 293: Own one pending frame, track partial writes, tolerate zero progress, reject new offers while busy.
- 294: Run at most the selected number of identical pending event callbacks per pass.
- 295: Exercise the monitor under startup, stale measurement, reset and invalid ADC scenarios.
- 296: Integrate the modules: default period 100 ms, freshness 250 ms, maximum temperature 80.0 C. Use Node_Due to request a sample; Node_Sample accepts a caller-provided ADC reading. Node_Poll evaluates freshness and processes up to two pending events. The application can flush the telemetry mailbox using an injected send function; the monitor preserves an existing pending frame and drops newer telemetry while busy. Invalid samples and stale/overtemperature conditions inhibit simulated relay output. Explicit reset and start required for restart. In this example, event callbacks count processed events; physical acquisition and transport remain external.

For 287–294:

    gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror ex287.c -o ex287
    ./ex287

For 295–296:

    gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror ex296.c monitor.c -o ex296
    ./ex296

Single-threaded, host simulation. Caller initializes objects and supplies valid contexts/callbacks. Tick updates must occur within one full wrap. Not physical firmware or a validated industrial protection system.
