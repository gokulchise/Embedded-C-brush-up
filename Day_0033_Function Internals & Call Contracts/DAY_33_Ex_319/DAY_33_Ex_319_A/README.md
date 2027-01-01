# Exercise 319 — Bounded recursive calls and stack-depth contracts

**Question:** Compute a uint64_t sum of up to 16 uint32_t values recursively, rejecting larger requests before recursion. Check empty input and output preservation.

**Explanation:** A depth limit bounds recursion depth, not target stack bytes; the compiler may inline or optimize calls. Verify actual stack consumption separately before MCU deployment.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
