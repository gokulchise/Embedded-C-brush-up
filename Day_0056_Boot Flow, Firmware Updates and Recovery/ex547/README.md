# Exercise 547 — Firmware image extent and partition validation

**Question / application requirement:** Validate a nonempty image within a 4096-byte partition at 0x08010000; reject crossing and overflow.

**Explanation:** Subtract the base only after checking the address; compare length to remaining capacity.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
