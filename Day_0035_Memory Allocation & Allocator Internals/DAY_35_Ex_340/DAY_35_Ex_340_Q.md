Exercise 340 — Aligned Bump Allocator Over Allocated Storage

Objective: 
	Implement a simple memory arena that allocates aligned storage sequentially.
	
typedef struct
{
    unsigned char *base;
    size_t cap;
    size_t used;

} Arena;

Illustration:

	- Example arena allocation.
	
	0			4 			8 		
	A | Padding |     B     |  Free space 	|
							|
							 ---> Next allocation 
	
	- Padding ensures that each allocated object satisfies its required alignment.
	
Actual output:
	Aligned bump allocation, exhaustion and reset: PASS


Explanation: 
	Advance a single allocation offset after accounting for alignment padding. 
	Individual allocations are not freed separately; resetting the arena invalidates its previous allocations.

Complexity: 
	O(1) per allocation.