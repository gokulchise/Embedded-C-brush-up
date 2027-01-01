# Exercise 1332: Software timer reset from ISR

## Practical question
Request inactivity timer restart from receive interrupt. Return command admission result; caller handles queue saturation.

## Expected behavior
Successful command admission, later expiry; queue-full failure handled by caller.

## Verification
Compile-only against mock API declarations; not executed.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
