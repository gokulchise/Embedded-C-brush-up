# Exercise 1384: Network command replay admission

## Practical question and requirements
Apply strictly increasing nonzero sequence in one authenticated session; no wrap or persistence. Authentication and session establishment are external.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
