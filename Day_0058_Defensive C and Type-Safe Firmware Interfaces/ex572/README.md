# Exercise 572 — Const-correct typed measurement views

## Question
Implement a read-only view of an array of temperature measurements. Compute the maximum without modifying the input, and reject an empty view without changing the output.

## Explanation
A view consists of a pointer and an extent; it borrows storage rather than owning it. A pointer to const Temperature prevents modification through that pointer, while still permitting the original owner to change a mutable array. The view is not a snapshot. Its pointer must remain valid for the full call and the count must match the actual array extent. A maximum over an empty set is not defined by this interface, so return failure without publishing a result. Initialization from the first element avoids incorrect results for all-negative readings.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_58.pdf, numbered code listings.
