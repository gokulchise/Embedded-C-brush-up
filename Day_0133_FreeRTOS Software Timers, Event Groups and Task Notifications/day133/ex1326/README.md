# Exercise 1326: Timer-triggered acquisition service

## Practical question
Timer callback sends a trigger to a bounded queue without blocking. Acquisition task receives five triggers; no ADC work inside callback. Queue full is explicit test failure.

## Expected behavior
Five simulated ADC samples 1000,1100,1200,1300,1400.

## Verification
Compile-only against mock API declarations; not executed.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
