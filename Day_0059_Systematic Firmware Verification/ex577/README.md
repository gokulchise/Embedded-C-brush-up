# Exercise 577 — Ordered interaction traces as test oracles

## Question
How can a test detect a driver that performs the correct operations in the wrong order? Build a bounded trace and compare it with an expected sequence.

## Explanation
A final return value does not describe all side effects. A trace records observable interactions, such as selecting a device, transferring a byte and releasing the device. An ordered oracle compares the number of events and each event in sequence. This detects missing, extra and reordered operations. A bounded trace must expose overflow rather than silently truncating the evidence. The oracle should describe the required contract, not merely reproduce the implementation.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_59.pdf, numbered code listings.
