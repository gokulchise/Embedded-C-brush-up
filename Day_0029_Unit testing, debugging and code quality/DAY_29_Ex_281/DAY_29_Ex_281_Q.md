Exercise 281 — Saturating Diagnostic Counters and Edge Counting

Objective: 
	Count individual fault occurrences without repeatedly incrementing the counter while a fault remains active.

	if (active && !previous && count < UINT32_MAX)
	{
		++count;
	}


Actual output:
	Rising edges=2; saturation: PASS


Explanation: 
	Count inactive-to-active transitions and stop incrementing at the maximum representable value.