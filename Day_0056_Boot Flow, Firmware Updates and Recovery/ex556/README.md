# Exercise 556 — Capstone: A/B update trial and fallback manager

**Question / application requirement:** Simulate installed confirmed v1, candidate v2 with two attempts, failed trials, fallback, successful confirmation and recovery.

**Explanation:** Integrates selection, pre-launch decrement and confirmation. Metadata is RAM simulation, no real image verification, flash or boot jump.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
