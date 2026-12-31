Exercise 300 — Native Unaligned Loads Through memcpy()

Objective: 
	Safely read a native integer from a potentially unaligned byte buffer.

Incorrect approach:
uint32_t value = *(uint32_t *)&buffer[1];


- This can violate alignment and effective-type requirements.


Correct approach:
uint32_t value;

memcpy(&value, &buffer[1], sizeof(value));


- The complete program checks the available buffer length before copying.


Actual output:
	Native load=0x12345678
	Unaligned load and bounds: PASS


Explanation: 
	memcpy() copies object representations without requiring the source address to satisfy uint32_t alignment. Native byte order still applies.