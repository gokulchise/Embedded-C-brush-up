Exercise 243 — Open-Addressed Hash Map with Tombstones

Objective: 
	Implement a bounded key-value database using linear probing and deletion markers.
	typedef enum
	{
		EMPTY,
		LIVE,
		DEAD
	} State;


Explanation: 
	Deleted entries become tombstones instead of empty slots, allowing subsequent lookups to continue through existing collision chains.

Actual output:
	Collisions, tombstone reuse, updates, full: PASS


Application: 
	Device identifier mapping, parameter lookup and command databases.