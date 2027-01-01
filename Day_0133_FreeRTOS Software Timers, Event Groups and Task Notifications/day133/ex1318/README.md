# Exercise 1318: Auto-reload periodic timer

## Practical question
Create a 5-tick periodic timer. Deliver at least three notifications; stop it without blocking a callback.

## Expected behavior
Three notifications consumed; stop command accepted.

## Verification
Compile-only against mock API declarations; not executed.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
