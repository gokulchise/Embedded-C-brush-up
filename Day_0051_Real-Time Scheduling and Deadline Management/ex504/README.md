# Exercise 504 — Exact utilization test for two periodic tasks

**Objective:** Evaluate C1/T1 + C2/T2 <= 1 exactly for two implicit-deadline periodic tasks without floating-point rounding.

**Task:** Implement the functions demonstrated in `main.c` and reproduce its test cases.

**Verification:** Run `sh verify.sh` from the day directory (or compile this source individually). CHECK failures terminate with a nonzero status.

**Explanation:** Evaluate C1/T1 + C2/T2 <= 1 exactly for two implicit-deadline periodic tasks without floating-point rounding. The main function demonstrates the normal case and boundary or rejection cases.
