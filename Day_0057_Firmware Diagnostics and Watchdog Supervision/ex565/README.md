# Exercise 565 — Reset streak and explicit degraded-mode policy

**Question / application requirement:** Enter latched degraded mode after 3 consecutive watchdog resets; recover only with stable operation and explicit request.

**Explanation:** Degraded status remains latched even if the consecutive reset count clears.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
