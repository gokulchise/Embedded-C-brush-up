# Exercise 1366: Integrated asynchronous peripheral service

## Practical question
Single-owner service accepts one request; completion token and deadline checks; timeout or bad result quarantines; explicit quiescence before reuse. Completion queue tested sequentially.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
