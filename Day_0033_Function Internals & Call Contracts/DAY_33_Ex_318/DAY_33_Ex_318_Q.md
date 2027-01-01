Exercise 318 — Array Parameter Adjustment and Minimum Extent

Objective: 
	Develop a checked function for calculating the average of four ADC samples.
	
static uint16_t avg4(
    const uint16_t a[static 4]);


Input: 
	100, 200, 300, 400.

Actual output:
	Average=250
	Minimum extent and bounded wrapper: PASS


Explanation: 
	The static 4 declaration requires the caller to provide access to at least four elements. 
	It does not automatically perform runtime validation. 
	The public wrapper validates the pointer and array length before calling this function.