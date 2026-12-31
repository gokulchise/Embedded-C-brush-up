Exercise 289 — Fresh Measurement Cache with Injected Time

Objective: 
	Store the latest valid measurement and reject it when its freshness period expires.
	
typedef struct
{
    bool valid;
    int32_t value;
    uint32_t stamp;

} Cache;


Explanation: 
	Inject a clock function and compare unsigned elapsed time against the configured freshness limit.

Actual output:
	Fresh at 99 ms; stale at 100 ms across rollover: PASS