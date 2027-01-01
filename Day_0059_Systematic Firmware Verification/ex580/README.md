# Exercise 580 — Temporal monitor for bounded response

## Question
Implement a test monitor that requires a response within five ticks after a command. Check exact deadline and timer wraparound.

## Explanation
A temporal property constrains behavior across observations. A command at tick t creates an obligation: a matching response must occur by t+5 inclusive. The monitor is independent of the driver and tracks pending, fulfilled or violated state. A late response cannot erase a violation. Unsigned modular subtraction works if elapsed time is less than one complete counter cycle. This test monitor assumes one outstanding command and observations in chronological order.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_59.pdf, numbered code listings.
