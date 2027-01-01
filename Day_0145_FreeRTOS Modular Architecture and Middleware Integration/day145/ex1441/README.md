# Exercise 1441 — Middleware publish-subscribe fanout

## Practical question
Deliver one event to subscribed static queues, report accepted and failed recipient masks. No atomic all-or-nothing delivery guarantee.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
