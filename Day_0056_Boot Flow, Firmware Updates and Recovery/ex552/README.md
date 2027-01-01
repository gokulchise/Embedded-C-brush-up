# Exercise 552 — Verified image eligibility and invalidation

**Question / application requirement:** Reject incomplete or unverified images; invalidate eligibility when data changes.

**Explanation:** The verified flag models a trusted verification result; it is not a signature verifier.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
