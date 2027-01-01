# Exercise 1333: ISR-to-task stream buffer

## Practical question
Transfer byte spans using one producer and one consumer. Handle partial writes, not just success/failure. Static 9-byte storage offers 8 usable bytes.

## Expected behavior
Partial send count and FIFO order verified by test double.

## Verification
Sequential host test double and/or pure C checks. Not a real kernel or ISR test.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
