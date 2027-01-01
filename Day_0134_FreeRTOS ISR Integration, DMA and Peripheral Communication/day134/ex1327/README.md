# Exercise 1327: UART receive queue ISR adapter

## Practical question
Copy a received byte to a static queue; report queue full; accumulate wake flag supplied by caller. Test 256 byte values and full queue.

## Expected behavior
Assertions complete; see source.

## Verification
Sequential host test double and/or pure C checks. Not a real kernel or ISR test.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
