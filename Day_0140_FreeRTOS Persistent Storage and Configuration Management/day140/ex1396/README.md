# Exercise 1396: Integrated dual-slot persistent configuration service

## Practical question and requirements
Model two independently erasable flash slots. Record: version, big-endian revision, big-endian setpoint, CRC-16, final commit marker. Program inactive slot only; recover newest valid record after simulated cuts after erase or any programmed byte. Atomic byte/erase model; actual flash may tear or have ECC constraints. Reject exhausted revision and ambiguous records.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
