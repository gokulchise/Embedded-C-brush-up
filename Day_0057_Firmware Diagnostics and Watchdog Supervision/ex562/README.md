# Exercise 562 — Diagnostic rate limiting with suppressed-event accounting

**Question / application requirement:** Allow one event per 100 ticks; count suppressed attempts and test wrap.

**Explanation:** Use modular elapsed time; poll within one counter revolution.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
