Exercise 307 — Array Pointers and Row Stride

Objective: 
	Access a 3×4 matrix using pointers to arrays and calculate individual row sums.
	
int matrix[3][4] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12}
};

int (*row)[4] = matrix;


-Expression				Type after applicable conversion
matrix					int (*)[4]
matrix[0]				int *
&matrix					int (*)[3][4]
&matrix[0]				int (*)[4]

Actual output:
	Row 0 sum=10
	Row 1 sum=26
	Row 2 sum=42
	Row stride=16 bytes; matrix size=48 bytes
	Array pointer checks: PASS


Explanation: 
	Incrementing a pointer to an array advances by an entire row, not an individual integer. The reported sizes are specific to the tested host.