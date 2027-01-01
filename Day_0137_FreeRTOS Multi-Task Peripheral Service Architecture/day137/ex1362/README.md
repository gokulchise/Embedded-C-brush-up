# Exercise 1362: SPI transaction cleanup contract

## Practical question
Inject select, transfer and deselect callbacks. Always attempt deselect after successful select; failed cleanup marks uncertain state.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
