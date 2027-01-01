# Exercise 596 — Capstone: Integrated voltage monitoring supervisor

## Question
Build a host-testable supervisor with session start/stop, validated voltage readings, freshness, a three-consecutive-high fault latch, guarded reset and centralized output policy. Verify exhaustive short event histories.

## Explanation
Combine the previous lessons into a bounded single-context service. The state contains session activity, measurement validity, captured timestamp, last voltage, consecutive-high count and a latched fault. Starting or stopping invalidates cached data and resets the count but preserves the latch. The event source is abstracted into GOOD (2500 mV), HIGH (3100 mV) and INVALID (rejected by the upstream decoder); only GOOD and HIGH are admitted during an active session. A high sample (>= 3000 mV) immediately blocks output and three consecutive accepted high samples latch the fault (invalid packets and silence do not advance or reset the count). Freshness is checked when deciding output, not only when receiving a sample. Reset is allowed only while inactive. The capstone models logical requests, not physical feedback. It deliberately uses a small nonwrapping time horizon for exhaustive verification.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_60.pdf, numbered code listings.
