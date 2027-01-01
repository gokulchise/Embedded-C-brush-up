Exercise 310 — Strided Matrix Views and Checked Indexing

Objective: 
	Access a logical matrix stored in a flat array containing padding between rows.
	
typedef struct
{
    const int *data;
    size_t cap;
    size_t rows;
    size_t cols;
    size_t stride;
} Matrix;

Illustration:

	1			2			3			999
	[0][0]		[0][1]		[0][2]		Padding 
	
	4			5			6			999
	[1][0]		[1][1]		[1][2]		Padding 
	
	- Logical columns = 3; physical row stride = 4 elements. 
	
Index calculation:
	index = row * stride + column;


Actual output:
	Matrix[1][2]=6
	Stride, overflow and bounds: PASS


Application: 
	Image processing, DMA buffers and multi-channel sensor storage.