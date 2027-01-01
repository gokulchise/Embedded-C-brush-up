# Exercise 586 — Capstone: Exhaustive controller trace verification

## Question
Build a small fault-latched controller and verify every six-event history against an independent state-transition table. Check the output invariant after each event.

## Explanation
This capstone combines behavioral equivalence, bounded exhaustive testing and safety invariants. The controller starts IDLE, enters RUN on START, returns to IDLE on STOP and enters FAULT on TRIP. RESET clears only FAULT. The reference table is written directly from the requirements; the implementation uses branches rather than the table. Four events across six positions produce 4^6 = 4096 histories and 24576 transitions. Test all histories from a fresh initial state and check output is requested only in RUN. This proves agreement over the enumerated domain, not correctness of arbitrary production hardware.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_59.pdf, numbered code listings.
