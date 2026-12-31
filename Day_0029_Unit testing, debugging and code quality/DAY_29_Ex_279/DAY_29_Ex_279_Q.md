Exercise 279 — Fault Severity and Deterministic Priority Selection

Objective: 
	Select the highest-priority fault when multiple faults are active simultaneously.
	
-Fault ID	Severity
0			Minor
1			Major
2			Critical
3			Critical

Explanation: 
	Select the highest severity. If multiple faults have equal severity, select the lowest fault identifier.

Actual output:
	Severity and equal-priority tie-break: PASS