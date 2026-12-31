Exercise 268 — UART Receive Error and Frame Resynchronization

Objective: 
	Recover valid communication frames following UART receive errors or buffer overflow.

Frame delimiter: 0x7E

	typedef struct
	{
		uint8_t buf[4];
		uint8_t frame[4];
		size_t n;
		size_t frame_len;
		bool collecting;
		unsigned accepted;
	} Parser;


Explanation: 
	Discard the incomplete frame when an error occurs. Wait for the next clean delimiter before collecting new data.

Actual output:
	Frame: 33 44; error/overflow resync: PASS


Application: 
	UART framing, parity-error handling and communication recovery.