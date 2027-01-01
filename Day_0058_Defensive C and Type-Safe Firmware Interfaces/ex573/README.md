# Exercise 573 — Compile-time typed dispatch using _Generic

## Question
Create a common readout interface for const voltage and current pointers using C11 _Generic. Make unsupported pointer types fail compilation and demonstrate that a pointer expression is evaluated once.

## Explanation
C11 generic selection chooses an association based on the compatible type of its controlling expression; that expression is not evaluated. Distinct pointer types provide an explicit dispatch domain. Here the API accepts pointers to const Voltage and const Current, and intentionally has no default association. The selection produces a function designator, then the actual pointer expression is passed as the argument. That argument is evaluated once. Mutable pointer types are not the same as pointers to const for association matching; this interface deliberately requires const-qualified pointees.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_58.pdf, numbered code listings.
