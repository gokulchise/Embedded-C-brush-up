# Exercise 1417 — Canonical trace event codec

## Practical question
Encode and decode a fixed seven-byte event: timestamp BE32, task ID 0–3, event ID 1–4, argument byte. Reject invalid IDs without changing output.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
