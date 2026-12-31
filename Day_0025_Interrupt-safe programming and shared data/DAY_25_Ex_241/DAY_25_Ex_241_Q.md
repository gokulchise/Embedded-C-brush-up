Exercise 241 — Sparse Set with Constant-Time Insertion and Removal

Objective: 
	Maintain a collection of active device identifiers with constant-time membership, insertion and removal.
	typedef struct
	{
		unsigned dense[16];
		size_t sparse[16];
		size_t n;
	} Set;


Explanation: 
	The dense array stores active identifiers. The sparse array maps each identifier to its dense-array position. Removal replaces the deleted element with the final active element.

Actual output:
	Active IDs=16; swap-delete: PASS


Complexity: 
	O(1) per operation. Removal does not preserve ordering.