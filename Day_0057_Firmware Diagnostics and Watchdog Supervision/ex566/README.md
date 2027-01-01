# Exercise 566 — Capstone: Windowed watchdog diagnostic supervisor

**Question / application requirement:** Combine epoch votes, feed window, first-fault capture and latch on missed deadline; reject stale votes.

**Explanation:** Model uses a 40..99 tick window and three task votes. At expiry it latches failure and stops feeding. Physical reset and watchdog setup are outside scope.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
