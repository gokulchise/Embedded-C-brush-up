# Exercise 314 — Typed callback context and registration lifetime

**Question:** Register a typed sensor callback and a caller-owned context, publish values, unregister before context expires, and reject invalid or duplicate registration.

**Explanation:** A context pointer is borrowed; it must outlive registration. Dispatch is synchronous and the callback must not change registry state or recursively publish. The typed context prevents accidental unrelated pointer use at the interface.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
