Exercise 273 — Retry Classification and Idempotent Operations

Objective: 
	Implement bounded communication retries according to the failure type and operation semantics.

	-Failure						Retry condition
	Request definitely not sent		Allowed within retry budget
	Completion uncertain			Only if repeating is safe
	Permanent failure				Not allowed
	Success							Stop retrying
	
Actual output:
	Idempotent retry, uncertain non-idempotent stop,
	budget: PASS


Explanation: 
	An idempotent operation can be repeated without introducing additional unintended effects. Do not blindly repeat commands that might already have executed