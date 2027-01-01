# Exercise 1331: Deferred event-group update from ISR

## Practical question
Request event group set via daemon command queue; propagate failure when queue full. Task must wait for actual bits, not infer immediate set.

## Expected behavior
Target integration: accepted command eventually sets bits; rejected command must be handled.

## Verification
Compile-only against mock API declarations; not executed.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
