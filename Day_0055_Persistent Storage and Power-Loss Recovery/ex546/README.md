# Exercise 546 — Capstone: Power-loss-aware dual-slot configuration

## Question / requirements
Implement two independent simulated erase units, each 16 bytes. Store magic, version, generation, interval and CRC with a separate commit marker. Erase only the inactive slot. Test power loss after each byte-programming step and each byte of the inactive-slot erase. Reject corrupt or ambiguous records.

## Explanation
The inactive slot is erased and the new body verified before a final separate commit-byte write. Boot selects the newest valid record. The model covers byte-operation boundaries, not arbitrary analog brownouts, actual flash program granularity or erase damage. No record is a separate status from ambiguous records. On hardware use separate erase sectors, device-approved program units, voltage supervision and hardware tests.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
