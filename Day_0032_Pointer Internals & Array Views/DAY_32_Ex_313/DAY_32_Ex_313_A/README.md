# Exercise 313 — restrict contracts with checked disjoint ranges

**Question:** Copy and transform values using restrict-qualified source and destination pointers only after validating disjoint ranges within the same backing array.

**Explanation:** Use offsets in the same known array, not relational comparisons between unrelated pointers. Validate both ranges by subtraction, then require non-overlap before entering the restrict function. Unsigned addition uses modular arithmetic.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
