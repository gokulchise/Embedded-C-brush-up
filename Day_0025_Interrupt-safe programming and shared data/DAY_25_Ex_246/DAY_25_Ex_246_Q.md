Exercise 246 — Capstone: Bounded Stable Priority Event Dispatcher

Objective: 
	Develop a priority-based embedded event dispatcher that preserves arrival order among events with identical priorities.

Application structure
	typedef struct
	{
		unsigned id;
		unsigned priority;
		uint64_t seq;
	} Event;


Event processing requirements
- Lower priority numbers execute first.
- Equal-priority events execute in FIFO order.
- Reject events when the queue is full.
- Prevent sequence-counter overflow.
- Use fixed-capacity storage.

Actual dispatch sequence
	Event ID	Priority	Execution order
		5			0			1
		1			1			2
		3			1			3
		7			1			4
		2			2			5
		6			2			6
		0			3			7
		4			3			8
	
Stable priorities, full/empty, sequence overflow: PASS


Complexity: 
	O(log N) insertion and extraction.

Application: 
	Industrial event processing, diagnostic queues and priority-based cooperative scheduling.