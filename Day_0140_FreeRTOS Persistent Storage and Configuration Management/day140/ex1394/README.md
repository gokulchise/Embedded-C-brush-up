# Exercise 1394: Newest committed slot selection

## Practical question and requirements
Select valid slot with greatest nonzero revision; equal revisions are ambiguous and rejected. No modular generation wrap.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
