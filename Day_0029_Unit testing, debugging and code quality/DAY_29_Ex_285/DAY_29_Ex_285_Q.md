Exercise 285 — Windowed Task-Health Voting for Watchdog Supervision

Objective: 
	Authorize watchdog refresh only when every required software task reports healthy operation within the supervision window.

-Monitoring window		Task A		Task B		Refresh permitted
	First				Healthy		Healthy				YES
	Second				Healthy		Missing				NO
	Missed window		Healthy		Healthy				NO
	
Actual output:
	Complete votes, missing votes, missed window: PASS


Explanation: 
	A supervisor evaluates task-health votes rather than refreshing the watchdog unconditionally.