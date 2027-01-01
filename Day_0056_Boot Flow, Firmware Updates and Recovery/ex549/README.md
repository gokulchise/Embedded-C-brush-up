# Exercise 549 — Bounded firmware manifest decoding

**Question / application requirement:** Decode a 16-byte FW01 manifest: board, version, image length, all big endian. Reject malformed records without changing output.

**Explanation:** Decode explicit fields and commit only after all structural checks.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
