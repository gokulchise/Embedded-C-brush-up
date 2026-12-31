Exercise 260 — Read-to-Clear Status and Single-Snapshot Dispatch

Objective: 
	Process multiple events from a status register whose flags are cleared automatically when read.

	uint32_t snapshot = read_status(device);

	if (snapshot & RX_FLAG)
	{
		/* Process received data */
	}

	if (snapshot & FAULT_FLAG)
	{
		/* Process fault */
	}


Actual output:
	RX handled
	FAULT handled
	Single-snapshot dispatch: PASS


Explanation: 
	Read the status register once and process every event using the saved snapshot.