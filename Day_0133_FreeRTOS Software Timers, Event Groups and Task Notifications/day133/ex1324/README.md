# Exercise 1324: No-overwrite notification mailbox

## Practical question
Publish a value with eSetValueWithoutOverwrite; reject another publication until consumed, including zero payload.

## Expected behavior
Assertions complete; see source.

## Verification
Sequential host test double and/or pure C checks. Not a real kernel or ISR test.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
