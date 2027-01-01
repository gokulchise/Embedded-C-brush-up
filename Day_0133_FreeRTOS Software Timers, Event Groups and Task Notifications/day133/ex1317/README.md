# Exercise 1317: Static one-shot timer

## Practical question
Create a static 5-tick one-shot timer; callback sends a counting notification to supervisor; verify exactly one expiry after waiting.

## Expected behavior
One expiry; no second expiry.

## Verification
Compile-only against mock API declarations; not executed.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
