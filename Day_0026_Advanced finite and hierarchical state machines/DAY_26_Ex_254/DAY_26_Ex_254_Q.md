Exercise 254 — Append-Only Diagnostic Journal and Recovery Scan

Objective: 
	Store diagnostic records sequentially and recover valid entries after an interrupted write.

Record format:
	[Error code] [Value] [XOR checksum] [Commit marker]


	Entry	Code	Value	Recovery
	1		1		10		ACCEPTED
	2		2		20		INCOMPLETE
	3		3		30		ACCEPTED
	
Actual output:
	Code=1 Value=10
	Code=3 Value=30
	Torn record skipped; full journal rejected: PASS


Application: 
	Fault history, diagnostic logging and maintenance records.