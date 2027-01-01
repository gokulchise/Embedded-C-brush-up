# Exercise 1374: Saturating PI controller with anti-windup

## Practical question
Fixed-period controller; error limited to +/-1000, integral 0–1000; conditional integration; duty per mille.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
