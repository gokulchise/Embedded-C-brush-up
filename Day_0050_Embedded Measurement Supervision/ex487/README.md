# Exercise 487 — Lifecycle admission and command contracts

**Objective:** Allow start only from READY with a valid interlock; stop returns to READY; reject invalid transitions.

**Task:** Implement the functions demonstrated in `main.c` and reproduce its test cases.

**Verification:** Run `sh verify.sh` from the day directory (or compile this source individually). CHECK failures terminate with a nonzero status.

**Explanation:** Allow start only from READY with a valid interlock; stop returns to READY; reject invalid transitions. The main function demonstrates the normal case and boundary or rejection cases.
