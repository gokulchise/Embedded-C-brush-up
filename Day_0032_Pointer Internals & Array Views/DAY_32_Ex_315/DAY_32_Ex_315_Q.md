Exercise 315 — Pointer-to-Pointer Ownership Replacement

Objective: 
	Safely replace a dynamically allocated buffer while preserving the existing allocation when memory allocation fails.
	
	
			Allocate replacement buffer
					|
			Check allocation success
					|
			Copy source data
					|
			Release old allocation
					|
			Publish new owner pointer

- Allocation failure leaves the old owner and its contents unchanged.

Actual output:
	Replacement: 20 30
	Ownership, aliasing and failure: PASS


Explanation: 
	Copy before releasing the original allocation, particularly when the source points into the old buffer.

- Dynamic memory allocation is intentionally used in this exercise to demonstrate ownership semantics.