# Exercise 574 — Typed callback adapter without function-pointer casts

## Question
Adapt a legacy sensor callback returning microvolts through an int32_t output pointer to a typed millivolt callback. Ensure failed reads and out-of-range readings leave the result unchanged.

## Explanation
Function pointers describe callable signatures. Two signatures with different pointed-to parameter types are not interchangeable just because their pointer representations look similar. Calling through an incompatible function pointer is undefined behavior. An adapter must have the exact required signature, invoke the legacy callback through its original type, validate its result, and convert the unit before committing a typed output. The void context pointer carries an object pointer; the caller must ensure its actual type and lifetime match the adapter contract.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_58.pdf, numbered code listings.
