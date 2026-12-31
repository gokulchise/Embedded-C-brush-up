Exercise 297 — C Bytes, Object Size and Representation

Objective: 
	Inspect the internal byte representation of a 32-bit integer without violating C aliasing rules.

Input:
	uint32_t value = UINT32_C(0x12345678);


Core implementation:
const unsigned char *bytes =
    (const unsigned char *)&value;

for (size_t i = 0; i < sizeof(value); ++i)
{
    printf("%02X ", (unsigned)bytes[i]);
}


Illustration:
	
	Integer value: 0x12345678 
	
	- Little-endian representation: 
		Offset 0 		Offset 1 		Offset 2 		Offset 3 
		78 				56 				34 				12 
		
	- Big-endian representation: 
		Offset 0 		Offset 1 		Offset 2 		Offset 3 
		12				34				56				78
		
Actual output:
	CHAR_BIT=8; sizeof(uint32_t)=4
	78 56 34 12
	Representation round trip: PASS


Explanation: 
	Character-type pointers can inspect an object's byte representation. The tested host uses little-endian byte ordering.