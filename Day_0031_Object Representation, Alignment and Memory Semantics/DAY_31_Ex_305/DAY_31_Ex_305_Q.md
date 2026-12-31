Exercise 305 — Overlap-Safe In-Place Buffer Compaction

Objective: 
	Remove processed bytes from a receive buffer without corrupting the remaining data.

Input:
uint8_t buffer[] = {10, 20, 30, 40, 50};


- Remove the first two bytes.

Illustration:

	- Original buffer 
	10		20		30		40		50	
					|
	  memmove(buffer, buffer + 2, 3 )
	
	30		40 		50 		- 		- 
	
	- New logical length = 3. 
	- Bytes beyond that length are unused. 
	
Actual output:
	Remaining: 30 40 50
	Overlap and bounds: PASS


Explanation: 
	Use memmove() when source and destination regions can overlap. Validate the current length and removal count before shifting data.

Application: 
	UART receive buffers and binary packet parsers.