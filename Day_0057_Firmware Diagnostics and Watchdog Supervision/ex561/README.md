# Exercise 561 — Overwrite-oldest trace ring with explicit loss accounting

**Question / application requirement:** Store four trace entries; overwrite oldest on overflow and count loss.

**Explanation:** Bounded ring preserves latest events; loss count is saturating.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
