# Exercise 553 — A/B slot selection with explicit recovery

**Question / application requirement:** Choose newest eligible image; exclude invalid or exhausted trials; return recovery if none.

**Explanation:** Use nonwrapping versions and deterministic lower-index tie break.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
