Exercise 282 — Rollover-Safe Timed Fault Qualification

Objective: 
	Assert a fault only when an abnormal condition continuously persists for a specified duration.

	if ((uint32_t)(now - since) >= delay)
	{
		fault_active = true;
	}

	Qualification period: 20 ms.

Actual output:
	20 ms qualification across rollover: PASS


Application: 
	Undervoltage protection, communication supervision and delayed fault detection.