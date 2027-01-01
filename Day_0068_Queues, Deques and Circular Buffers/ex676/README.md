# Exercise 676 — Capstone: Transactional variable-length packet queue

## Practical question
Store nonempty packets of 1–5 bytes with a one-byte length prefix in a 12-byte ring. Reject full/invalid writes and insufficient output capacity without consuming data. Test every seven-operation history of small/large enqueue and dequeue.

## Complexity
O(K) enqueue/dequeue for K payload bytes; fixed 12-byte queue.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
2187 histories; 15309 packet FIFO checks; rollback: PASS
```
