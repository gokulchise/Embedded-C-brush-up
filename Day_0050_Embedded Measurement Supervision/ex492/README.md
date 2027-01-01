# Exercise 492 — Bounded diagnostic queue and loss accounting

**Objective:** Maintain a three-entry FIFO and saturating lost-event counter when new records are rejected.

**Task:** Implement the functions demonstrated in `main.c` and reproduce its test cases.

**Verification:** Run `sh verify.sh` from the day directory (or compile this source individually). CHECK failures terminate with a nonzero status.

**Explanation:** Maintain a three-entry FIFO and saturating lost-event counter when new records are rejected. The main function demonstrates the normal case and boundary or rejection cases.
