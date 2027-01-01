# Exercise 563 — Windowed watchdog timing policy

**Question / application requirement:** Permit feed from tick 40 inclusive to 100 exclusive only when healthy.

**Explanation:** This is an abstract timing policy, not a hardware watchdog register configuration.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
