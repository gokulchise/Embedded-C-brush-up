# Exercise 315 — Pointer-to-pointer ownership replacement

**Question:** Implement replacement of an owned dynamically allocated uint16_t array using allocate-copy-commit-free. Inject allocation failure and preserve the original owner.

**Explanation:** The caller owns the old malloc allocation, or NULL. The source must be valid for n elements and may alias the old array. Allocate and copy before freeing it; only successful replacement transfers ownership. Zero length explicitly releases the old allocation. Allocation callback returns malloc-compatible storage.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
