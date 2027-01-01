# Exercise 591 — Periodic acquisition with explicit overload accounting

## Question
Implement a phase-locked acquisition scheduler that processes at most one job per call, coalesces earlier overdue releases and counts the skipped jobs.

## Explanation
A cooperative scheduler must define what happens when it falls behind. This policy retains the most recent due release and discards earlier overdue releases, rather than performing an unbounded catch-up loop. With a monotonic nonwrapping clock in this model, elapsed / period + 1 gives the number of releases due. Advance the next release by that count times the period. Use a wide intermediate and reject an update that cannot represent its next release.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_60.pdf, numbered code listings.
