# Exercise 493 — Actuator intent versus confirmed output

**Objective:** Keep requested output separate from readback; flag mismatches and request OFF on failure.

**Task:** Implement the functions demonstrated in `main.c` and reproduce its test cases.

**Verification:** Run `sh verify.sh` from the day directory (or compile this source individually). CHECK failures terminate with a nonzero status.

**Explanation:** Keep requested output separate from readback; flag mismatches and request OFF on failure. The main function demonstrates the normal case and boundary or rejection cases.
