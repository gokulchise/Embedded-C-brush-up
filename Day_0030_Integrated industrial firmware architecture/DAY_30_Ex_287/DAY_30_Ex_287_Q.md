Exercise 287 — Validated Configuration and Transactional Commit

Objective: 
	Validate proposed system parameters before replacing the active configuration.
	
typedef struct
{
    uint32_t period;
    uint32_t freshness;
    int32_t limit;

} Config;


-Parameter					Valid range
Sampling period				10–1000 ms
Measurement freshness		Sampling period to 5000 ms
Temperature threshold		0–125°C

Actual output:
	Invalid config preserved; valid config committed: PASS


Explanation: 
	Reject the entire configuration if any parameter is invalid.