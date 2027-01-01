# Exercise 1393: Commit marker record validation

## Practical question and requirements
Validate 4-byte record [version,value,complement,commit]. Reject erased marker, invalid version, or corrupt complement. Educational integrity only.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
