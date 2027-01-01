# Exercise 436 — Capstone: Defensive TLV configuration decoder

**Question:** Decode mandatory interval (type 1, two BE bytes) and enabled (type 2, one byte). Reject unknown or duplicate types, truncation, and values outside interval 10–1000 or enabled 0–1.

**Explanation:** Parse into a local candidate; commit only when both required fields and the complete input are valid. Maximum frame length is seven bytes.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
