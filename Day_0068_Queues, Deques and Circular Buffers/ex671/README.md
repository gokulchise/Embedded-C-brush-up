# Exercise 671 — Two-span ring-buffer read view

## Practical question
Expose unread data as at most two contiguous read-only spans without copying; views expire on mutation.

## Complexity
O(1) span construction; O(1) auxiliary.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
72 head/length cases; zero-copy spans: PASS
```
