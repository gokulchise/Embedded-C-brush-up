# Exercise 1329: Counting ISR task notification

## Practical question
Use vTaskNotifyGiveFromISR and ulTaskNotifyTake to count completion events. Test batches of 1 through 64.

## Expected behavior
Assertions complete; see source.

## Verification
Sequential host test double and/or pure C checks. Not a real kernel or ISR test.

Use the package README for building with the pinned kernel. ISR wrappers return or accumulate the wake flag; the actual interrupt handler initializes it to pdFALSE and invokes the target port yield macro at ISR exit. No mock headers in production. All object lifetimes and exclusive ownership must be guaranteed by the caller.
