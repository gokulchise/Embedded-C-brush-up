Exercise 275 — Transaction Identifiers and Stale Completions

Objective: 
	Prevent delayed completion events from previous transactions from modifying the current transaction's result.

	if (!transaction->busy || id != transaction->active_id)
	{
		return false;
	}


Test sequence:
	-Event						Result
	Start transaction 1			Accepted
	Cancel transaction 1		Retired
	Start transaction 2			Accepted
	Delayed completion 1		Rejected
	Completion 2				Accepted
	Duplicate completion 2		Rejected
	
Actual output:
	Current result=3500;
	stale and duplicate completions: PASS


Application: 
	UART, SPI, I2C and DMA asynchronous completion callbacks.