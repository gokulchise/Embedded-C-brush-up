# Exercise 491 — Consecutive failure qualification and recovery

**Objective:** Enter degraded mode after three consecutive failed reads; recover after two consecutive good reads.

**Task:** Implement the functions demonstrated in `main.c` and reproduce its test cases.

**Verification:** Run `sh verify.sh` from the day directory (or compile this source individually). CHECK failures terminate with a nonzero status.

**Explanation:** Enter degraded mode after three consecutive failed reads; recover after two consecutive good reads. The main function demonstrates the normal case and boundary or rejection cases.
