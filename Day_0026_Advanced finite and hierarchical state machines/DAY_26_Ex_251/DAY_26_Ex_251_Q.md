Exercise 251 — Dual-Slot Configuration and Power-Cut Simulation

Objective: 
	Preserve the previous configuration until a replacement record has been successfully committed.

	Step 1 - Existing configuration
			Slot A 						Slot B 
			VALID . 100 ms 				ERASED 
			
	Step 2 - Interrupted write 
			Slot A 						Slot B 
			VALID . 100 ms 				INCOMPLETE 
				
	Step 3 - Successful write 
			Slot A 						Slot B 
			VALID . 100 ms 				VALID . 200 ms 
	

Actual output:
	13 cut/completion boundaries:
	old or new record recovered: PASS


Explanation: 
	Place both slots in separate erase blocks. Erase and update only the inactive slot, preserving the active record.