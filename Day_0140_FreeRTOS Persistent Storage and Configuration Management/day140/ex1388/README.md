# Exercise 1388: Canonical configuration record codec

## Practical question and requirements
Encode version, revision and setpoint as seven bytes, big endian; reject invalid version, zero revision or setpoint above 1000, preserve output on rejection.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
