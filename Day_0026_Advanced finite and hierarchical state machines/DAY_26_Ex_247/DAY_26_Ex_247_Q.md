Exercise 247 — Flash Programming Model and Erase Boundaries

Objective: 
	Simulate Flash memory programming and block erase operations.

Configuration:
	-Parameter			Value
	Erase blocks		4
	Block size			32 bytes
	Total capacity		128 bytes
	Erased byte			0xFF


	Erased byte 							Programmed byte 
	1	1	1	1	1	1	1	1	1	|	1	0	1	0	0	0	0	0	
	0xFF 									0xA0
	
	- Programming changes bits from 1 to 0. An erase operation restores bits to 1.

Actual output:
	0-to-1 write rejected; adjacent block preserved: PASS


Application: 
	STM32 Flash memory drivers and EEPROM emulation.