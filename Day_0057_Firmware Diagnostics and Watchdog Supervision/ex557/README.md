# Exercise 557 — Reset-cause snapshot and selective acknowledgement

**Question / application requirement:** Capture selected reset flags and preserve unrelated flags in a simulated register.

**Explanation:** Model only; actual STM32 RCC reset flags have device-specific clear semantics, not independent W1C bits.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
