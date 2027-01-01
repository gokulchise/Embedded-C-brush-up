# Exercise 1320: Retriggerable software timeout

## Practical question
Reset a one-shot timer to model a retriggerable communication inactivity timeout. Test that a reset before expiry postpones the callback; timing test requires real kernel.

## Expected behavior
No notification during first short wait; expiry during longer wait. Assumes timely scheduling.

## Verification
Compile-only against mock API declarations; not executed.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
