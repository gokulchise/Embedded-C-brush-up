Exercise 257 — Register Access Permissions and Reserved Bits

Objective: 
	Modify writable register fields without affecting reserved or read-only bits.

Input:
	uint32_t reg = 0xA5A50003U;

	#define WRITABLE_MASK 0x0000000FU


Core operation:
	*reg = (*reg & ~mask) | value;


Actual output:
	Register=0xA5A5000B
	Permissions and reserved bits: PASS


Explanation: 
	Validate the requested mask against the register's writable mask before updating it.