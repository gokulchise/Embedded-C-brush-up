# Exercise 662 — Bounded configuration undo history

## Practical question
Save previous setting values in a four-entry undo stack. Reject updates if history is full; undo restores previous value.

## Complexity
O(1) update and undo; O(4) history.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
400 300 200 100 
Bounded undo history: PASS
```
