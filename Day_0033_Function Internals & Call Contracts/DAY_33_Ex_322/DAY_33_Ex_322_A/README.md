# Exercise 322 — Variadic calls and default argument promotions

**Question:** Implement a fixed-schema variadic diagnostic function accepting a small integer, float and int32_t. Read the promoted types correctly and compare decoded values.

**Explanation:** On the tested host, uint8_t and uint16_t promote to int; float promotes to double. Explicitly cast the final argument to int32_t and pass the first as int to make the schema portable. A variadic callee cannot verify actual argument count or type; callers must obey the schema.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
