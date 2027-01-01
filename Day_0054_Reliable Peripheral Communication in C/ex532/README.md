# Exercise 532 — Bounded I2C bus-clear recovery model

## Question / requirements
Simulate up to nine SCL pulses to release SDA, stop early if released, and report failure if SCL is held low or SDA remains stuck.

## Explanation
A real open-drain bus-clear sequence must observe SCL high, honor electrical timing and avoid interfering with another bus master. This is a software-only model.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
