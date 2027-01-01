# Exercise 594 — Diagnostic queue conservation and loss accounting

## Question
Design a four-entry diagnostic FIFO with drop-newest overflow. Verify the conservation invariant: submitted = consumed + pending + dropped.

## Explanation
Bounded queues are necessary when RAM and execution time are constrained. A drop-newest policy retains existing evidence, explicitly rejecting new records once the queue is full. Each submission must appear in exactly one of three categories: consumed, pending or dropped. The conservation equation catches silent loss or double consumption; a separate FIFO oracle checks ordering. Counters in this exercise are bounded by a ten-action test horizon.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_60.pdf, numbered code listings.
