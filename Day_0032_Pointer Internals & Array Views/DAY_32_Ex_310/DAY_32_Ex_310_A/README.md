# Exercise 310 — Strided matrix views and checked indexing

**Question:** Read a two-dimensional logical matrix from a flat int array with padding between rows. Validate shape and checked indexing without overflowing size_t.

**Explanation:** The layout uses row*stride+column. Validate stride >= columns and the last row using division before computing the offset; the caller supplies a real backing array of capacity elements.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
