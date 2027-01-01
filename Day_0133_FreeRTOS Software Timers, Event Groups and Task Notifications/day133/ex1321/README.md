# Exercise 1321: Runtime timer period change

## Practical question
Change the period of an inactive one-shot timer, which also starts it; verify callback delivery.

## Expected behavior
One notification within the modeled timeout.

## Verification
Compile-only against mock API declarations; not executed.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
