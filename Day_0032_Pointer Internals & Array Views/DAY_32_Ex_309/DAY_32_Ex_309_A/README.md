# Exercise 309 — Read-only spans and transactional subviews

**Question:** Implement a borrowed read-only byte span and a bounded subspan operation. Preserve output on invalid offset or length.

**Explanation:** Check offset <= length and count <= length-offset before pointer arithmetic. Empty spans can have null data; never perform even zero-offset arithmetic on null. Caller guarantees backing storage and lifetime.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
