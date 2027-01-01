# Exercise 442 — Fault schedule injection with resource-ledger verification

**Question:** Inject acquisition failures at each of four resource stages and verify reverse-order cleanup with no remaining ownership.

**Explanation:** The ledger records live resources and release order, independently of the initialization result.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
