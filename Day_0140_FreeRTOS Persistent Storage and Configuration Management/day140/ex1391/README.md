# Exercise 1391: Debounced configuration write service

## Practical question and requirements
Coalesce rapid updates for three ticks, but force write after ten ticks from first dirty event. Failed write preserves dirty state; successful write clears.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
