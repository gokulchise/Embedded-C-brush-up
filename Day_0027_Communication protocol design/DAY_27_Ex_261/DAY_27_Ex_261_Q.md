Exercise 261 — Write-Only Register Shadow and Failure Handling

Objective: 
	Maintain a software copy of a write-only hardware register.

	typedef struct
	{
		uint8_t shadow;
		uint8_t hardware;
		bool fail;
		bool known;
	} Device;


Actual output:
	Shadow=0xA2; failed writes preserve shadow: PASS


Explanation: 
	Update the shadow only after a confirmed successful write. If a hardware write has an uncertain outcome, invalidate the shadow before using it again.