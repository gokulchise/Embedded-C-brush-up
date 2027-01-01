Exercise 343 — Sorted Free Intervals and Adjacent Coalescing

Objective: 
	Merge adjacent free memory regions to reduce external fragmentation.
	
typedef struct
{
    unsigned start;
    unsigned len;

} Range;


Example:

	- Before release 
		0 - 3 (Free) 		4 - 7 (Used) 		8 - 11 (Free) 
								|
				Release blocks 4 - 7 and merge 
				
			Blocks 0 - 11 -> One contiguous free region. 
			
Actual output:
	Two-sided coalescing, overlap rejection: PASS


Explanation: 
	Maintain a sorted free list and combine adjacent intervals whenever memory is released.