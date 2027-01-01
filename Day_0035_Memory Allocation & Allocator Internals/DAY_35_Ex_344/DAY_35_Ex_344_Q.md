Exercise 344 — Allocator Metadata Invariants and Corruption Checks

Objective: 
	Detect invalid memory allocator metadata before performing allocation or release operations.

Metadata representation:
-Tag		Meaning
0			Free block
1–8			Start of an allocated region and its length
255			Continuation block

Valid example:
	03 FF FF 00 02 FF 00 00


- The first allocation occupies three blocks, and the second occupies two blocks.

Actual output:
	Missing/orphan continuation and run overflow rejected: PASS


Explanation: 
	Check region lengths, continuation markers and allocator boundaries before trusting the stored metadata.