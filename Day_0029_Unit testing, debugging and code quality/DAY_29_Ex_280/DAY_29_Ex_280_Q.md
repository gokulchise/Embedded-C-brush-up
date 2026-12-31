Exercise 280 — First-Fault Freeze-Frame Diagnostic Capture

Objective: 
	Capture diagnostic information when the first fault occurs and preserve it during subsequent faults.

	typedef struct
	{
		bool valid;
		uint32_t time;
		uint32_t mask;
		int32_t reading;

	} Freeze;


Actual output:
	First fault: t=20, reading=850; preserved: PASS


Explanation: 
	Record the first failure's operating conditions instead of allowing subsequent failures to overwrite the original diagnostic information.

Application: 
	Motor controllers, automotive diagnostics and industrial equipment troubleshooting.