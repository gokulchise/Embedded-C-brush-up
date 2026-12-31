Exercise 278 — Asymmetric Sample-Based Fault Qualification

Objective: 
	Prevent transient measurement disturbances from generating unnecessary faults.

Requirements: 
	Assert a fault after three consecutive abnormal samples. Clear the active fault after two consecutive normal samples.
	
	[1]		[2]		[3]		[4]		[5]		[6]		[7]
	OK 		BAD 	BAD 	BAD 	OK 		OK 		OK 
	0 		0 		0 		1 		1 		0 		0 
	- Top: incoming samples. 
	- Bottom: qualified fault state.
	
	
Actual output:
	3 bad samples trip; 2 good samples clear: PASS


Application: 
	Overcurrent detection, temperature protection and sensor fault filtering.