Exercise 258 — Write-One-to-Clear (W1C) Event Acknowledgment

Objective: 
	Acknowledge selected interrupt flags without clearing unrelated pending events.
	
	
	Initial status 							0x07 
		Bit 2 			Bit 1 		Bit 0 
		1 				1			1 
	Acknowledgment mask 					0x02 
		Bit 2 			Bit 1 		Bit 0
		0 				1 			0 
	Final status 							0x05 
		Bit 2 			Bit 1 		Bit 0 
		1 				0 			1
	- Writing a one acknowledges bit 1 while leaving bits 0 and 2 unchanged.


Actual output:
	Status=0xA5; unrelated flags preserved: PASS


Important: 
	For an actual W1C register, write the acknowledgment mask directly rather than performing a conventional read-modify-write operation.