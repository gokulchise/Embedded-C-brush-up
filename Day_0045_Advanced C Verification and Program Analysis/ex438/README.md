# Exercise 438 — Independent reference oracle for saturating arithmetic

**Question:** Compare signed 8-bit saturating addition against an independent widened arithmetic oracle for every input pair.

**Explanation:** The implementation checks boundaries before adding; the reference widens then clamps.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
