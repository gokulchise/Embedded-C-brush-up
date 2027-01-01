# Exercise 441 — Transition coverage with explicit decision instrumentation

**Question:** Test all combinations of three motor states and four events; record visited decisions.

**Explanation:** An independent expected-state matrix checks behavior. A 12-bit mask measures state/event coverage, not compiler branch coverage.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
