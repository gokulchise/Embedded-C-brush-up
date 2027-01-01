# Exercise 551 — Sequential update-chunk assembly

**Question / application requirement:** Assemble ABCDEF in two chunks; reject gaps, duplicate offsets and overflow.

**Explanation:** Require sequential offsets and validate total capacity before writing.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
