# Exercise 1361: Peripheral request priority arbitration

## Practical question
Select highest priority request (lower numeric value); stable FIFO among ties. Validate every descriptor.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
