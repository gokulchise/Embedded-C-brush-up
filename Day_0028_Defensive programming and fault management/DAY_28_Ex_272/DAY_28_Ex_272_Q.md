Exercise 272 — I2C Combined Register Read and Bus Cleanup

Objective: 
	Read a two-byte sensor register using a repeated START condition.
	
					START
					  |
			Device address + Write
					  |
				Register address
					  |
				Repeated START
					  |
			Device address + Read
					  |
			Read first byte + ACK
					  |
			Read final byte + NACK
					  |
					STOP


Actual output:
	START -> write register -> repeated START -> read -> STOP
	All 8 failure positions and output preservation: PASS


Explanation: 
	Preserve the output measurement unless the complete transaction succeeds. The simulated bus is released on every acquired transaction exit.