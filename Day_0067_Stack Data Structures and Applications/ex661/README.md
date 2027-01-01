# Exercise 661 — Checked postfix expression evaluator

## Practical question
Evaluate space-separated single digits and + - * / using a stack. Reject invalid grammar, zero division, int32 overflow and excessive depth.

## Complexity
O(N) time; O(8) operand storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
Result=20
8 invalid expressions; rollback: PASS
```
