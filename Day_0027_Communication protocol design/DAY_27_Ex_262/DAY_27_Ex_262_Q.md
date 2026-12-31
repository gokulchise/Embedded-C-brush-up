Exercise 262 — Set and Clear Aliases Versus Read-Modify-Write

Objective: 
	Demonstrate how hardware set/reset registers avoid losing unrelated bit updates.
	
	- Read-modify-write
	Read register: 00
	Another operation sets bit 1: 10
	Write stale snapshot + bit 0
	01
	Bit 1 update lost

	- Set alias
	Initial register: 00
	Another operation sets bit 1: 10
	Set bit 0 using hardware alias
	11
	Both updates preserved



Actual output:
	Stale RMW lost bit 1
	Alias set/clear preserved unrelated update: PASS


STM32 application: 
	GPIO BSRR register-based pin control.