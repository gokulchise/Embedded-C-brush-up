Exercise 269 — SPI Chip-Select Lifecycle and Cleanup

Objective: 
	Ensure that SPI chip select is released after a successful transaction or a transfer failure.
	
- Illustrative active-LOW chip-select timing:
	 	__________												    ________
	CS			  |												   |
				  |________________________________________________|
								 Transaction active 
				   _   _   _   _   _   _   _   _   _   _   _   _
				  | | |	| | | | | | | | | | | | | | | | | | | | | 
	SCK	__________| |_| |_| |_| |_| |_| |_| |_| |_| |_| |_| |_| |___________	
		Assert CS 												 Release CS 
		
Actual output:
	CS cleanup on success and each byte failure: PASS


Explanation: 
	Every transaction that acquires chip select must release it after the transfer is quiescent. 
	A rejected busy request must not release another transaction's chip select.