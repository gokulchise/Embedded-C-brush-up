# Exercise 1426 — Integrated task trace and deadline supervisor

## Practical question
Model three independent jobs, release and finish events; reject duplicate releases, reject finish without active job, track deadline miss once per accepted completion, count invalid transitions and track maximum response time. Deadline is inclusive. Caller serializes events.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
