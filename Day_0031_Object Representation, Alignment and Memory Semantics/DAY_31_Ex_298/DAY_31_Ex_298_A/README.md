# Exercise 298 — ABI member offsets, padding and array stride

**Objective:** Measure offsets, alignment, total size and stride; compare reordered members without assuming an ABI.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run `./exercise` with assertions enabled. See output.txt for actual host output.
