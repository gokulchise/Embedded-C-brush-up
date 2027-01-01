# Exercise 1335: UART receive error and resynchronization

## Practical question
Feed a task-owned parser with bytes and explicit loss indications. Discard until LF after error or oversized line; test error at each partial length. Hardware adapter must reliably signal loss and discard queued pre-loss bytes.

## Expected behavior
Assertions complete; see source.

## Verification
Sequential host test double and/or pure C checks. Not a real kernel or ISR test.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
