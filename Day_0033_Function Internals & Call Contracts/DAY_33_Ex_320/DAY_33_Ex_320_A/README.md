# Exercise 320 — Function pointer compatibility and typed adapters

**Question:** Adapt two different simulated sensor functions to a common read callback. Do not cast incompatible function pointers; preserve output on failure.

**Explanation:** A typed adapter converts the context pointer back to the correct live object type and invokes the actual function with its declared signature. Context pairing is a caller contract.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
