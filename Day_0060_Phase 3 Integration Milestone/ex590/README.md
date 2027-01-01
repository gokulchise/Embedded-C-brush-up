# Exercise 590 — Hysteresis with qualified threshold transitions

## Question
Design a monitor that enters an alarm after three consecutive readings >= 3000 mV, and leaves it after two consecutive readings <= 2800 mV. Reset the pending count when the condition is not met.

## Explanation
Hysteresis introduces separate trip and recovery thresholds. Consecutive-sample qualification adds temporal filtering. In NORMAL, only high samples advance the trip counter; in ALARM, only low samples advance recovery. Mid-band samples preserve the active state but reset qualification progress. The threshold equality convention is explicit. This monitor is not a fast hardware protection circuit: the delay depends on sampling and scheduling.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_60.pdf, numbered code listings.
