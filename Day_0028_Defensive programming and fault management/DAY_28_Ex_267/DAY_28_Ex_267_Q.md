Exercise 267 — UART Partial Writes and Transmit Progress

Objective: 
	Implement UART transmission that handles partially accepted data without duplicating previously transmitted bytes.
	typedef struct
	{
		uint8_t wire[8];
		size_t used;
		size_t limit;
		bool fail;
	} Uart;


Input: 
	Five bytes, with a maximum acceptance of two bytes per operation.
	
	Initial state 					0 / 5 bytes accepted 
	1		2		3		4		5		
	
	First write 					2 / 5 bytes accepted 
	(1)		(2)		3		4		5
	
	Second write 					4 / 5 bytes accepted 
	(1) 	(2) 	(3) 	(4) 	5 
	
	Final write 					5 / 5 bytes accepted 
	(1) 	(2) 	(3) 	(4) 	(5) 
	
Actual output:
	Sent=5; partial/zero progress and failure: PASS


Explanation: 
	Maintain the number of bytes accepted and resume transmission from that position.