# Exercise 1379: AT response and unsolicited event routing

## Practical question and requirements
Classify complete lines by exact terminal status or +CEREG: prefix; unknown lines remain data. Assumes modem-specific configured grammar.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
