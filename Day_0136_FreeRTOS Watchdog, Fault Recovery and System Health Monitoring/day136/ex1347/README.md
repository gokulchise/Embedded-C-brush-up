# Exercise 1347: Heartbeat freshness monitor

## Practical question
Track three independently timestamped task heartbeats; return a mask of missing or stale tasks. Age at limit is stale.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
