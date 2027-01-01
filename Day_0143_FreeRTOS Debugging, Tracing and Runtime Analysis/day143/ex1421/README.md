# Exercise 1421 — Trace-based task residency accounting

## Practical question
Account elapsed ticks to outgoing task (IDs 0–2) or idle (3). Reject invalid task IDs. Saturate counters; assume elapsed less than a full wrap.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
