# Exercise 323 — Single-exit resource cleanup with goto

**Question:** Acquire two buffers, inject allocation failures at each step, compute a result and use a single cleanup label to release acquired resources. Preserve output on failure.

**Explanation:** Initialize ownership pointers to NULL. Every failure jumps to cleanup; free(NULL) is valid. Release in reverse acquisition order. Allocation failure is injected deterministically; sanitizers check tested paths.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
