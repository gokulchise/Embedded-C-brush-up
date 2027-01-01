# Exercise 489 — Session-tagged event admission

**Objective:** Reject events from previous sessions and prevent generation wrap from reviving stale events.

**Task:** Implement the functions demonstrated in `main.c` and reproduce its test cases.

**Verification:** Run `sh verify.sh` from the day directory (or compile this source individually). CHECK failures terminate with a nonzero status.

**Explanation:** Reject events from previous sessions and prevent generation wrap from reviving stale events. The main function demonstrates the normal case and boundary or rejection cases.
