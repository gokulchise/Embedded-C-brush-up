# Exercise 526 — Capstone: Transactional DMA receive-buffer service

## Question
Implement an 8-byte simulated DMA receive staging buffer and published snapshot. Accept completion only for active generation, valid residual, and confirmed quiescence. Cancel without publishing; preserve previous snapshot on failure.

## Explanation
Staging buffer is device-owned while active or stopping. Completion publishes only a successful nonempty bounded transfer. Cancellation requires confirmed quiescence. Simulated hardware must stop writing before confirmation; no real DMA or cache maintenance.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
