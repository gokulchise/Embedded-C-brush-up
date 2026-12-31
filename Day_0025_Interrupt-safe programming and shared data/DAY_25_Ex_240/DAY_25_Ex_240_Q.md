Exercise 240 — Fixed-Domain Bitset and Set Algebra

Objective: 
	Represent up to 64 independent identifiers using a single uint64_t variable.
	uint64_t mask = UINT64_C(1) << id;


	- Operation				Expression
	Insert					set \|= mask
	Remove					set &= ~mask
	Membership				set & mask) != 0
	Union					a \| b
	Intersection			a & b
	Difference				a & ~b
	
Actual output:
	Union, intersection, difference and bit 63: PASS


Application: 
	Fault flags, event masks and peripheral availability tracking.