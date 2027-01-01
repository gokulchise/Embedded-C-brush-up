# Exercise 505 — Fair round-robin dispatch with bounded scanning

**Objective:** Select the next ready task in a circular scan of at most four entries.

**Task:** Implement the functions demonstrated in `main.c` and reproduce its test cases.

**Verification:** Run `sh verify.sh` from the day directory (or compile this source individually). CHECK failures terminate with a nonzero status.

**Explanation:** Select the next ready task in a circular scan of at most four entries. The main function demonstrates the normal case and boundary or rejection cases.
