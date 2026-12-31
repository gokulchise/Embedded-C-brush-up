Exercise 276 — Capstone: Nonblocking Sensor Transaction Supervisor

Objective: 
	Integrate nonblocking communication, transaction deadlines, bounded retries, cancellation acknowledgment and stale completion rejection.

1. Complete modular project
ex276/
├── supervisor.h
├── supervisor.c
├── main.c
├── README.md
└── output.txt


2. Public APIs
bool Supervisor_Start(
    Supervisor *s,
    uint32_t now,
    uint32_t timeout,
    unsigned attempts);

void Supervisor_Poll(
    Supervisor *s,
    uint32_t now);

bool Supervisor_CancelAck(
    Supervisor *s,
    uint64_t id,
    uint32_t now);

bool Supervisor_Complete(
    Supervisor *s,
    uint64_t id,
    bool ok,
    unsigned value);


3. State machine
							 |		|
							 | IDLE |
							 |      |
								|
								| ( Start ) 
								|
	_______________________	|		|	( OK ) 		 |      |
   | 				  	 	|  BUSY |--------------> | DONE |
   |	   --------------->	|	    |				 |      |
   |	  |( Ack + retry )	     |
   |	  |		                 |				
   |   |	        |			 |
	-> | CANCELLING |		     |
	   |            |            |
			|				 	 | ( I/O Failure ) 
			|				 	 |
( No 		|				 	 |
  Retries 	|				 	 |
  Left )	|				 	 |
			|			 	 |		  |
		     --------------> | FAILED |
							 |		  |
	- A timed-out transaction must receive cancellation acknowledgment before another attempt starts.
	
4. Actual application verification
	-Operation									Result
	Start transaction near tick rollover		PASSED
	Poll before deadline						BUSY
	Poll at deadline							CANCELLING
	Reject completion during cancellation		PASSED
	Retry after matching acknowledgment			PASSED
	Reject stale transaction ID					PASSED
	Successful measurement						3500
	Preserve last good measurement on failure	PASSED
	Exhausted retry budget						FAILED state

Actual program output:
	Last good=3500;
	timeout, retry, cancellation, stale ID: PASS							