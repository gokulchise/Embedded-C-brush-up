Exercise 308 — One-Past Pointers and Bounded Iteration

Objective: 
	Calculate the sum of an array using pointer-based iteration.
	
const uint16_t *end = array + count;

for (const uint16_t *p = array; p != end; ++p)
{
    sum += *p;
}


Actual output:
	Sum=100
	One-past and empty ranges: PASS


Explanation: 
	A one-past pointer represents the end of an array but must never be dereferenced. 
	The implementation handles empty ranges separately to avoid pointer arithmetic on NULL.