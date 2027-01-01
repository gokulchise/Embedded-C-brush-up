# Exercise 317 — Function arguments and structure return

**Question:** Pass a sample structure by value, modify the local copy, and return a new structure without modifying the caller object. Demonstrate that pointer members are copied, not the pointed-to objects.

**Explanation:** C passes arguments by value. Structure copies preserve member values, including pointer values; this is not a deep copy. The target ABI determines whether registers, stack slots or a hidden return pointer are used.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
