# Exercise 554 — Trial attempt accounting before launch

**Question / application requirement:** Consume trial attempt before handoff; simulate reboot by clearing running identity.

**Explanation:** Real attempt accounting requires durable, power-loss-safe metadata before execution transfer.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
