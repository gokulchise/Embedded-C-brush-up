Exercise 264 — Bounded Peripheral-Ready Polling

Objective: 
	Wait for a simulated peripheral readiness flag without creating an infinite polling loop.

	-Scenario						Result
	Ready within poll budget		READY
	Never becomes ready				TIMEOUT
	Hardware fault detected			IO_ERROR
	Zero poll budget				TIMEOUT
	
Actual output:
	Ready at limit, timeout, fault and zero budget: PASS

Application: 
	RCC oscillator startup, ADC readiness and peripheral initialization.

Note: 
	A bounded number of polling attempts is not equivalent to a precise elapsed-time timeout.