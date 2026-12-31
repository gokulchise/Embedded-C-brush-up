Exercise 249 — Generation Counters and Selecting the Newest Record

Objective: 
	Identify the most recently committed configuration, including generation-counter rollover.
	uint32_t difference = a - b;


	Generation A	Generation B	Comparison of A to B
		10				9				NEWER
		0			4294967295			NEWER
		5				5				EQUAL
		0			2147483648			AMBIGUOUS
	
Actual output:
	Generation 0 newer than UINT32_MAX;
	ambiguity rejected: PASS


Explanation: 
	Modular arithmetic handles rollover, provided the generation difference remains within the unambiguous half-range.