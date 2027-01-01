# Exercise 1338: Static task memory budget

## Practical question
Account for stack words, actual StaticTask_t size and a reserved byte budget for three tasks. Exclude compiler padding and port-specific extra memory from the model.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
