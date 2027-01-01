Exercise 338 — Over-Aligned Allocation and Size Rounding

Objective: 
	Allocate memory that satisfies a specified alignment requirement using aligned_alloc().

Input: 
	Requested size = 100 bytes; alignment = 64 bytes.

Illustration:

	Requested memory = 100 B 
	Round allocation = 128 B 
	- Allocation size is rounded to a multiple of 64 bytes 
	
void *p = aligned_alloc(64, 128);


Actual output:
	Requested=100 Allocated=128 Alignment=64; PASS


Application: 
	DMA buffers, cache-aligned data and optimized numerical processing. Supported extended alignments are implementation-dependent.