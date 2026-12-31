Exercise 271 — I2C Seven-Bit Addresses and Wire Encoding

Objective: 
	Convert a seven-bit I2C address into its corresponding read and write address bytes.

	uint8_t address_byte = (uint8_t)((address << 1U) | read_bit);
	
For example:
	
	7-bit I2C address 	=> 0x48 
	
	Write address byte 	=> 0x90 [ 0x48 << 1 ] 
	1 	0	0	1	0	0	0	0	
	
	Read address byte 	=> 0x91 [ 0x48 << 1 ]
	1	0	0	1	0	0	0	1	
	
	- The final bit specifies the transfer direction: 0 = Write, 1 = Read. 
	
Actual output:
	Address 0x48 -> write 0x90, read 0x91; PASS


Important: 
	If the peripheral driver accepts a seven-bit address, do not shift an already encoded address again.