# Exercise 579 — Failure injection at each acquisition boundary

## Question
Create a three-resource initialization routine and prove that every injected acquisition failure releases previously acquired resources in reverse order.

## Explanation
Initialization is a transaction over resource ownership. A failure after acquiring a clock, bus or sensor must unwind only the resources actually acquired, in reverse order. Testing just the first failure misses partial initialization defects. Use a deterministic fake backend with a fail-at index; for this model, release never fails. A trace proves both the absence of leaks and the order of cleanup.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_59.pdf, numbered code listings.
