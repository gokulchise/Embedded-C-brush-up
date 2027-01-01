# Exercise 1336: Integrated DMA completion supervisor

## Practical question
Use a bounded queue plus notification bits for completion and queue-loss signaling. Task owns lifecycle and generation. Reject stale records, latch fault on failed transfer or queue loss; no restart before explicit hardware reconciliation. Verify all modeled event histories.

## Expected behavior
Assertions complete; see source.

## Verification
Sequential host test double and/or pure C checks. Not a real kernel or ISR test.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
