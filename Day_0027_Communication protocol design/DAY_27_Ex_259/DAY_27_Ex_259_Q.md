Exercise 259 — Mixed Read/Write and W1C Register Composition

Objective: 
	Safely construct a register write value when configuration and interrupt flags share the same register.

	#define RW_MASK  0x03U
	#define W1C_MASK 0x30U


Core operation:
	*word = ((snapshot & RW & ~mask) | value) | ack;


Actual output:
	Write=0x13 Register=0xA3
	Mixed RW/W1C: PASS


Explanation: 
	Preserve the required RW fields but write ones to W1C fields only when intentionally acknowledging them.