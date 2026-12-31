Exercise 253 — Rotating Erase Blocks and Wear Accounting

Objective: 
	Distribute Flash erase operations across multiple memory blocks.
	size_t block = generation % BLOCKS;

	Block 0 -> 25 erases 
	Block 1 -> 25 erases 
	Block 2 -> 25 erases 
	Block 3 -> 25 erases 
	- Actual distribution of 100 simulated writes across four erase blocks.

Actual output:
	Block 0: 25 erases
	Block 1: 25 erases
	Block 2: 25 erases
	Block 3: 25 erases
	100 writes balanced across four blocks: PASS


Application: 
	Flash endurance management and persistent industrial configuration. This demonstrates a basic rotation strategy rather than a complete wear-leveling implementation.