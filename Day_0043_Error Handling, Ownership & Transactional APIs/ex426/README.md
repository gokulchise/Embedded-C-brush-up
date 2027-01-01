# Exercise 426 — Capstone: Transactional sensor configuration service

Objective: Validate interval 10–1000 ms and gain 1–8, perform ordered simulated writes, compensate or block until readback reconciliation.

Explanation: Track cached configuration separately from confirmed physical state. Compensation can fail; a successful readback is required before further writes.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
