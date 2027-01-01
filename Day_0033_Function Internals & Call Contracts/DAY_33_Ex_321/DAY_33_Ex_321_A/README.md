# Exercise 321 — C11 generic selection and typed dispatch

**Question:** Use _Generic to dispatch uint16_t, int32_t and float samples to typed print functions, check single evaluation and reject unsupported types in a negative compile test.

**Explanation:** Select a function designator first, then pass the argument. The controlling expression is not evaluated. Typedefs match compatible types, not distinct nominal names.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
