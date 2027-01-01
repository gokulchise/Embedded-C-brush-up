# Exercise 550 — Compatibility and anti-rollback admission policy

**Question / application requirement:** Admit board 7, version >=12 and length 1..4096. Test old version and wrong board.

**Explanation:** The version floor is an input policy, not protected monotonic storage. Authenticity must be verified separately.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
