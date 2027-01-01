# Exercise 503 — Nonpreemptive blocking and urgent-job latency

**Objective:** Simulate a nonpreemptive job running for 5 ticks and an urgent job arriving at tick 1.

**Task:** Implement the functions demonstrated in `main.c` and reproduce its test cases.

**Verification:** Run `sh verify.sh` from the day directory (or compile this source individually). CHECK failures terminate with a nonzero status.

**Explanation:** Simulate a nonpreemptive job running for 5 ticks and an urgent job arriving at tick 1. The main function demonstrates the normal case and boundary or rejection cases.
