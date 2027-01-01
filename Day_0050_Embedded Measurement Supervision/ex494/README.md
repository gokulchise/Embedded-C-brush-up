# Exercise 494 — Coherent measurement snapshots and revision pairing

**Objective:** Publish measurements only when both channels were acquired under the active configuration revision.

**Task:** Implement the functions demonstrated in `main.c` and reproduce its test cases.

**Verification:** Run `sh verify.sh` from the day directory (or compile this source individually). CHECK failures terminate with a nonzero status.

**Explanation:** Publish measurements only when both channels were acquired under the active configuration revision. The main function demonstrates the normal case and boundary or rejection cases.
