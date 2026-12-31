Exercise 252 — Versioned Record Migration and Safe Defaults

Objective: 
	Maintain configuration compatibility when firmware updates change the stored data format.

	-Parameter				Version 0	Version 1
	Sampling interval		Seconds		Milliseconds
	Example stored value	2			2000
	Migration				Required	Not required
	
Actual output:
	Legacy 2 seconds -> 2000 ms
	CRC failure -> disabled defaults: PASS


Explanation: 
	Validate the old record before converting its parameters into the new format. Invalid records use predefined safe defaults.