# Exercise 571 — Tagged measurement visitor with exhaustive dispatch

## Question
Build a variant measurement that carries either temperature in centidegrees Celsius or voltage in millivolts. Safely dispatch to unit-specific thresholds and reject unknown tags.

## Explanation
A tagged union couples a discriminator with a union of alternative payloads. A union does not track which member is logically active. The application must ensure the tag and the payload agree, and must read only the member established by the matching constructor. A visitor or switch centralizes the mapping from tag to operation. Return a separate success status because a rejected tag is different from a valid measurement that does not cross a threshold.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_58.pdf, numbered code listings.
