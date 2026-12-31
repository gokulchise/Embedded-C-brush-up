Exercise 277 — Active Conditions and Latched Fault History

Objective: 
	Maintain separate records of currently active faults and previously detected faults.
	
	typedef struct
	{
		uint32_t active;
		uint32_t latched;

	} Fault;


Core operations:
	f->active = active;
	f->latched |= active;

Clear only fault-history bits that are no longer active.

-Operation							Active	Latched
Two faults detected					0x03	0x03
Second fault recovered				0x01	0x03
Clear inactive history				0x01	0x01
Recover and clear remaining fault	0x00	0x00

Actual output:
	Active faults cannot be cleared; history clear: PASS