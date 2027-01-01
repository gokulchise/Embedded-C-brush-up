# Exercise 440 — Invariant-driven verification of a bounded queue

**Question:** Compare a four-slot ring FIFO with a simple array model through 10000 deterministic push/pop operations.

**Explanation:** Check occupancy, index ranges, tail relation, FIFO contents and failure preservation after every operation.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
