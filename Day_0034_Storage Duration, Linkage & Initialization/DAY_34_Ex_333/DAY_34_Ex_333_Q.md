Exercise 333 — Thread-Local Storage and Independent Object Instances

Objective: 
	Maintain an independent counter for each thread using C11 thread-local storage.
	
static _Thread_local unsigned count;

Illustration:

	Worker A 				Worker B 			Main thread 
	3 						5					9
	Independent count 		Independent count 	Unchanged 
	
Actual output:
	TLS: worker A=3 B=5 main=9; PASS


Application: 
	Per-thread diagnostic data and independent task contexts. Bare-metal and RTOS implementations require appropriate thread-local storage support.