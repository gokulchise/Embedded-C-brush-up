# Exercise 248: Portable configuration record and CRC validation

Objective: Encode a portable big-endian record with CRC-16/CCITT-FALSE and final commit marker. Validate length, fields, version and CRC.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled).

Educational host model: byte programming with 1-to-0 transitions and atomic 32-byte block erase; no physical flash testing.
