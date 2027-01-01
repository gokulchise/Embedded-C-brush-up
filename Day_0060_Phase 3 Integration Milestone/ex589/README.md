# Exercise 589 — Sequence ordering and freshness admission

## Question
Accept a new sensor packet only if its 8-bit sequence is newer than the last accepted packet and its 8-bit timestamp is no more than 10 ticks old. Model rollover explicitly.

## Explanation
Freshness and ordering solve different problems. Age measures elapsed time since capture, whereas a sequence number distinguishes newer from duplicate or reordered samples. In an eight-bit sequence space, a modular difference of 1–127 denotes newer, 0 denotes duplicate and 128 is ambiguous. A difference of 129–255 denotes older under the bounded ordering assumption. Timestamp subtraction is meaningful only if the real elapsed time is below a full timer cycle. Require both predicates before changing the cached sample.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_60.pdf, numbered code listings.
