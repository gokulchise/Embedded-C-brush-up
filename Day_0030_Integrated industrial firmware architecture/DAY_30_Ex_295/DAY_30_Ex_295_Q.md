Exercise 295 — Scenario-Driven Integration Verification

Objective: 
	Verify the interaction between sensor acquisition, freshness monitoring, fault latching and command processing.
	
-Test scenario				Expected result
Startup							Relay OFF
Valid measurement and START		Relay ON
Measurement becomes stale		Relay OFF
Measurement recovers			Fault remains latched
RESET and START					Relay ON
Invalid ADC measurement			Relay OFF

Actual output:
	Startup, stale measurement, reset, invalid ADC: PASS