# Exercise 548 — Cortex-M vector-table plausibility checks

**Question / application requirement:** Check initial MSP alignment and range, Thumb bit, and reset-handler extent in a simulated image.

**Explanation:** Plausibility is not authentication or a complete boot handoff. Memory ranges are illustrative.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
