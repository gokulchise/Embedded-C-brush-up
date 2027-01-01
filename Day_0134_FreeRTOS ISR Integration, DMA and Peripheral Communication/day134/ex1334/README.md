# Exercise 1334: Generation-tagged DMA completion queue

## Practical question
Send immutable completion records from ISR. Reject completion tokens from older transactions; treat DMA buffer lifetime as separate hardware contract.

## Expected behavior
Assertions complete; see source.

## Verification
Sequential host test double and/or pure C checks. Not a real kernel or ISR test.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
