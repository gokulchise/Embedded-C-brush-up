# Exercise 307 — Array pointers and row stride

**Question:** Use int (*)[4] to iterate a 3 by 4 matrix, calculate row sums and demonstrate the types and sizes of matrix, matrix[0], &matrix and &matrix[0].

**Explanation:** A pointer to an array advances by a complete row. matrix decays to a pointer to its first row in most expressions, matrix[0] decays to int *, &matrix has type int (*)[3][4], and &matrix[0] has type int (*)[4]. sizeof suppresses decay.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
