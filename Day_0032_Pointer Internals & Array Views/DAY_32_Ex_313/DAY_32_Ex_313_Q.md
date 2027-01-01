Exercise 313 — restrict Contracts with Checked Disjoint Ranges

Objective: 
	Apply a transformation using restricted pointers only after ensuring that the source and destination ranges do not overlap.
	
static void add_one(
    uint32_t *restrict dst,
    const uint32_t *restrict src,
    size_t n)
{
    for (size_t i = 0; i < n; ++i)
        dst[i] = src[i] + UINT32_C(1);
}


Actual output:
	Transformed: 2 3 4
	Disjoint restrict contract: PASS


Explanation: 
	restrict allows the compiler to make aliasing assumptions. The wrapper validates disjoint offsets within a common backing array before calling the restricted function.

- Violating the applicable restrict contract can cause undefined behavior.