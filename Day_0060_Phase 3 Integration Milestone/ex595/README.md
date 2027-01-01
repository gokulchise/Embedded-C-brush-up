# Exercise 595 — End-to-end enable policy and independent test oracle

## Question
Implement a logical actuator-enable policy using five conditions: active session, fresh measurement, voltage in range, no latched fault, and backend available. Test every combination against an independent oracle.

## Explanation
An integrated controller should centralize its output policy rather than letting unrelated modules directly energize a load. Here all five prerequisites must hold. Represent each failing prerequisite with a separate reason bit so diagnostics can report multiple simultaneous blockers. The reason mask must be zero for enable to be permitted. Use an independent truth-table oracle for permission and one-condition mutation tests to confirm that no interlock is silently omitted.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_60.pdf, numbered code listings.
