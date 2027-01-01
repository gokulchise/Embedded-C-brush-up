# Exercise 1353: Reset diagnostic record codec

## Practical question
Encode reset cause and boot count in fixed five-byte record with version and XOR checksum. Reject single-bit corruption. Checksum is educational, not cryptographic.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
