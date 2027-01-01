# Exercise 560 — First-fault freeze frame and saturating occurrence count

**Question / application requirement:** Preserve initial fault time and cause; increment occurrence counter without wrapping.

**Explanation:** Keep the first recorded context and count later occurrences independently.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
