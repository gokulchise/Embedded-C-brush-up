# Exercise 531 — I2C combined transaction with repeated START

## Question / requirements
Model a register read: START, write address, register byte, repeated START, read address, read byte with NACK, STOP. Inject failure at every pre-STOP phase.

## Explanation
S=start, W=write address, R=register, s=repeated start, A=read address, N=read with NACK, P=stop. The simplified model assumes STOP can be generated after a failed phase; arbitration loss or stuck lines require different handling.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
