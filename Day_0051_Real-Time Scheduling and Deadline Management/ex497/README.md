# Exercise 497 — Modular deadline ordering and half-range ambiguity

**Objective:** Compare 32-bit modular timestamps, explicitly reject distances of exactly half the counter range.

**Task:** Implement the functions demonstrated in `main.c` and reproduce its test cases.

**Verification:** Run `sh verify.sh` from the day directory (or compile this source individually). CHECK failures terminate with a nonzero status.

**Explanation:** Compare 32-bit modular timestamps, explicitly reject distances of exactly half the counter range. The main function demonstrates the normal case and boundary or rejection cases.
