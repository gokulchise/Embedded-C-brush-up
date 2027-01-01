# Exercise 311 — Pointer tables and const-qualified access paths

**Question:** Use a read-only table of pointers to const sensor values. Distinguish const int *, int *const and const int *const. Reject invalid table indices.

**Explanation:** const int * prohibits modification through that pointer; int *const prevents reassignment; const int *const does both. Const access does not make an originally mutable object immutable through all aliases.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
