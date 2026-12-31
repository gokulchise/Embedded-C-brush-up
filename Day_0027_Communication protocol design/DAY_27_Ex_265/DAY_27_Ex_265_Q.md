Exercise 265 — Ordered Peripheral Initialization and Rollback

Objective: 
	Initialize peripheral resources in the correct sequence and reverse completed stages when initialization fails.


	Initialization
		Clock		-> 		Configure		-> 		Enable
	- If enabling fails, roll back configuration and then release the clock.
	
	
Actual output:
	Failure stage 0: READY
	Failure stage 1: ROLLED BACK
	Failure stage 2: ROLLED BACK
	Failure stage 3: ROLLED BACK
	Ordered init and rollback: PASS