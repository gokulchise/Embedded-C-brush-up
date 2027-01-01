# Exercise 592 — Actuator command tokens and acknowledged state

## Question
Implement a single outstanding actuator request. Distinguish requested output from confirmed output; accept acknowledgements only for the current token and matching requested state.

## Explanation
An output request is software intent, not evidence of physical actuation. An acknowledgement can establish the backend-reported state only if its identity and value match the outstanding command. Assign monotonically increasing tokens without reuse; reject exhaustion rather than allowing ambiguous wraparound. A timeout invalidates knowledge of the physical state and closes the outstanding request. The application must choose a hardware-specific recovery path.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_60.pdf, numbered code listings.
