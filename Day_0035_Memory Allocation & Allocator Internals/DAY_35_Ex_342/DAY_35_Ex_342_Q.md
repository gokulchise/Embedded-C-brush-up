Exercise 342 — Contiguous Allocation and External Fragmentation

Objective: 
	Understand why allocation can fail even when sufficient total memory remains.
	
Illustration:

	0		1		2		3		4		5		6		7	
	U 		F  		U  		F 		U  		F  		U 		F 
	
	- Total free block => 4 
	- Largest contiguous free run => 1 
	
	(x) Request for 2 contiguous block: Rejected 
	
	U = used; F = free 
	
Actual output:
	Free blocks=4 Largest run=1; fragmentation: PASS


Explanation: 
	External fragmentation divides free memory into separate regions, preventing larger contiguous allocations.