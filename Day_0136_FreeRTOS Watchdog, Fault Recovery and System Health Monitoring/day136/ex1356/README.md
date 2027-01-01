# Exercise 1356: Integrated epoch watchdog supervisor

## Practical question
Single owner consumes health reports from static queue. All three current-epoch healthy votes required within refresh window [3,10); duplicates/stale rejected; unhealthy report, loss or expiry latches inhibit. Refresh callback mocked. No automatic restart.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
