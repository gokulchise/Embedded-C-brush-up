# Exercise 312 — Pointer-to-pointer cursor transactions

**Question:** Decode big-endian uint16_t values from a bounded cursor. Update the caller cursor and remaining length only on successful read.

**Explanation:** Validate the pointer-to-pointer, remaining count and destination. Decode locally before committing cursor, count and result. The caller owns the cursor variables and ensures nonoverlap of the output objects and valid storage.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
