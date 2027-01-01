# Exercise 1346: Integrated task diagnostic supervisor

## Practical question
Evaluate three task snapshots for stack margin and missed deadlines. Report independent masks and sticky historical fault mask. Host test supplies synthetic snapshots; real integration queries stack watermark outside timing-critical paths.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
