Exercise 292 — Portable Telemetry Frame with Integrity Check

Objective: 
	Encode temperature and alarm status into a portable binary communication frame.

Input: Temperature = 36.5°C; alarm = OFF.

	Header 		Version 	Temp H 		Temp L 		Alarm 		Checksum 
	AA 			01 			02			FD 			00 			AA 
	- Temperature encoded using an offset of 400 in fixed-point units; checksum is the modulo-256 sum.

Actual output:
	AA 01 02 FD 00 AA
	Frame and single-bit corruption: PASS