Exercise 337 — Checked Flexible-Array Allocation

Objective: 
	Dynamically allocate a sensor packet containing a variable number of measurements.
	
typedef struct
{
    size_t n;
    uint16_t values[];

} Packet;


Safe allocation:
if (n > (SIZE_MAX - sizeof(Packet)) /
         sizeof(uint16_t))
{
    return NULL;
}

Packet *p = malloc(
    sizeof(Packet) + n * sizeof(uint16_t));


Explanation: 
	A flexible array member allows variable-length data to be stored within a single allocation. Validate the size calculation before allocating memory.

Actual output:
	Packet: count=3 value=3500
	Flexible array and overflow: PASS