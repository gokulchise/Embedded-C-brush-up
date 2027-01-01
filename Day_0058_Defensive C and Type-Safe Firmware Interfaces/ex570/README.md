# Exercise 570 — Exclusive operating modes versus independent flags

## Question
Decode an external mode ID and an independent status bitmap. Reject unsupported values without changing the previous state. Explain the difference between enumeration and bit flags.

## Explanation
An enum describes a named domain of values, while a bitmask represents multiple independent conditions. C does not guarantee that enum objects can hold only the named enumerators. External values must be validated explicitly. Decode stable wire IDs using a switch rather than casting arbitrary bytes to an enum. Validate reserved bits separately. Construct a local candidate and commit only after both validations succeed. A combined mode/flags record then remains coherent on rejection.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_58.pdf, numbered code listings.
