# Exercise 555 — Trial confirmation bound to the running image

**Question / application requirement:** Reject confirmation with wrong slot or version; accept running trial identity only.

**Explanation:** Confirmation uses simulated trusted running identity. Production needs trusted boot context and image identity.

**Verification:** Compile and run `main.c` using the parent `verify.sh`. Assertions use always-on CHECK. See `output.txt` for recorded output. Host simulation only.
