Exercise 270 — SPI Full-Duplex Clocking and Dummy Bytes

Objective: 
	Read a simulated sensor register by transmitting dummy bytes to generate clock pulses.

	-Transfer	MOSI	MISO
	1			0xA0	0x00
	2			0xFF	0x12
	3			0xFF	0x34
	
Actual output:
	TX: A0 FF FF; RX measurement=0x1234; PASS


Explanation: 
	SPI transmits and receives simultaneously. Dummy bytes generate the additional clock pulses required to receive response data.