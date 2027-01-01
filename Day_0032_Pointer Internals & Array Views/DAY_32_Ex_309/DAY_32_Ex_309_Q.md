Exercise 309 — Read-Only Spans and Transactional Subviews

Objective: 
	Extract a bounded view from an existing buffer without copying its contents.
	
typedef struct
{
    const uint8_t *data;
    size_t len;
} Span;

Illustration:
	
	Original span - 5 bytes 
	0		1		2		3		4
	10		20		30		40		50
	
	- Subview: Offset = 1, length = 3. 
	- No data is copied. 
	
Actual output:
	Subview: 20 30 40
	Bounds and transactional subviews: PASS


Explanation: 
	Validate the requested range using length - offset to avoid addition overflow. Preserve the destination span when validation fails.