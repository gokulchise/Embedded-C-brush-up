Exercise 299 — Overflow-Safe Alignment of Storage Offsets

Objective: 
	Round memory offsets up to a specified power-of-two alignment without integer overflow.
	

Required function:
bool align_up(size_t offset,
              size_t alignment,
              size_t *out);


	-Offset		Alignment	Result
	13			8			16
	16			8			16
	13			3			Rejected
	13			0			Rejected
	SIZE_MAX	8			Overflow rejected
	

Core implementation:

size_t remainder = offset & (alignment - 1U);

size_t add = remainder
           ? alignment - remainder
           : 0U;

if (offset > SIZE_MAX - add)
    return false;

*out = offset + add;

	- The complete implementation validates the alignment and output pointer before executing this calculation.


Actual output:
	13 aligned to 8 = 16
	Alignment and overflow: PASS



Application: 
	Memory pools, DMA buffer allocation and memory layout management.