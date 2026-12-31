Exercise 250 — Commit Marker and Interrupted Single-Slot Writes

Objective: 
	Prevent partially written configuration records from being accepted after a power failure.

		Erase destination block
				|
		Program configuration data
				|
		Program CRC-16
				|
		Program final commit marker

	- A record is accepted only when its commit marker, CRC and other validation checks are correct.
		
Actual output:
	12 partial writes rejected;
	erased old single slot lost: PASS


Limitation: 
	Single-slot storage cannot recover the previous configuration once its erase block has been erased.