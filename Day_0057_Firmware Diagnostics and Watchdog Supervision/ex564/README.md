# Exercise 564 — Epoch-tagged task health votes

**Question / application requirement:** Collect three task bits in current epoch; reject stale/invalid votes and clear on advance.

**Explanation:** Each vote must identify the current monitoring interval; no silent epoch reuse.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
