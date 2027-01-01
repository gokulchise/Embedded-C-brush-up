Exercise 345 — Transactional Allocation with a Memory Budget

Objective: 
	Replace a dynamically allocated buffer while respecting a fixed memory budget and preserving the previous allocation on failure.

Memory budget: 16 bytes.

-Operation									Peak requested memory		Result
Allocate 6 bytes							6 bytes						Accepted
Replace with 11 bytes						17 bytes					Rejected
Replace with 8 bytes, injected failure		14 bytes					Rejected
Replace with 10 bytes						16 bytes					Accepted

Actual output:
	Budget=16 live=10; rollback and peak limit: PASS


Explanation: 
	Allocate the replacement before freeing the original buffer. This preserves existing data when allocation fails, but temporarily requires memory for both allocations.

- The budget counts requested payload bytes, not internal allocator overhead.