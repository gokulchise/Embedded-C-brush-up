# Exercise 559 — Retained crash record with explicit wire encoding

**Question / application requirement:** Encode version, PC and reset cause in 10 bytes with CRC-8; reject corruption and preserve output.

**Explanation:** Use explicit encoding rather than copying structure padding; CRC detects accidental corruption, not tampering.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
