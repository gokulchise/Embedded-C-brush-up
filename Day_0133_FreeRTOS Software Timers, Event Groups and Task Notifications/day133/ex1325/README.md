# Exercise 1325: Event group barrier

## Practical question
Synchronize two tasks with xEventGroupSync; use dedicated bits and require both participants to arrive.

## Expected behavior
Both tasks pass barrier.

## Verification
Compile-only against mock API declarations; not executed.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
