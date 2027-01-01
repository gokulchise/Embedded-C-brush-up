# Exercise 1364: Bounded UART transmission progress

## Practical question
Preserve unsent suffix when injected write returns partial progress; reject impossible progress and do not retry uncertain write.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
