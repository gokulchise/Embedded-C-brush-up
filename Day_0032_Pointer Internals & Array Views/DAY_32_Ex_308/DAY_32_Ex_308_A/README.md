# Exercise 308 — One-past pointers and bounded iteration

**Question:** Sum a bounded uint16_t array using a one-past pointer; support empty input and reject invalid pointers. Use uint64_t output and check accumulation overflow.

**Explanation:** One-past may be formed and compared within the same array but never dereferenced. A null pointer is accepted only for an empty range; the caller must supply a real array of at least n elements.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
