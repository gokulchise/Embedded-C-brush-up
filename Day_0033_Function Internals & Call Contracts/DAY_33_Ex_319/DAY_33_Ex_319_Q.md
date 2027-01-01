Exercise 319 — Bounded Recursive Calls and Stack-Depth Contracts

Objective: 
	Implement recursive summation with a maximum permitted recursion depth.
	
#define MAX_DEPTH 16U

static uint64_t recursive_sum(
    const uint32_t *a,
    size_t n)
{
    if (n == 0U)
        return 0;

    return (uint64_t)a[0] +
           recursive_sum(a + 1, n - 1U);
}

Illustration:

			sum(a, 3)
				|
			a[0] + sum(a + 1, 2)
				|
			a[0] + a[1] + sum(a + 2, 1)
				|
			a[0] + a[1] + a[2] + 0

- Every recursive call reduces the remaining element count until the base case is reached.

Actual output:
	16-value sum=68719476720
	Recursion depth contract: PASS


Explanation: 
	The checked wrapper rejects more than 16 elements. Bounding recursion depth does not establish exact stack consumption; that requires target-specific analysis.