Exercise 248 — Portable Configuration Record and CRC Validation

Objective: 
	Encode configuration parameters into a portable binary record protected by CRC-16.

Input:
	typedef struct
	{	
		uint32_t generation;
		uint16_t interval;
		uint8_t enabled;
	} Record;

	Record config = {42U, 200U, 1U};


Generated record format:
	Magic 			{r.v}
	Version			{r.v}
	Generation		{r.v}
	Interval		{r.v}
	Enabled			{r.v}
	CRC-16			{r.v}
	Commit marker
	
	-Total record size: 12 bytes


Actual output:
	C7 01 00 00 00 2A 00 C8 01 DE 58 A5
	96 single-bit corruptions rejected: PASS


Explanation: 
	Explicit serialization avoids structure-padding and endianness dependencies.