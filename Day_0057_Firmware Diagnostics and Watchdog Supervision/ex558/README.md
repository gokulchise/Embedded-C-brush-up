# Exercise 558 — Exception-frame extent and stack plausibility

**Question / application requirement:** Check an aligned basic 32-byte exception frame against a simulated stack range.

**Explanation:** Only basic frame plausibility; real exception handling also validates EXC_RETURN, stacking faults and extended FPU frames.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
