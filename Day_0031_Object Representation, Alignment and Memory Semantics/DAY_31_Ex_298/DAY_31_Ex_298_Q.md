Exercise 298 — ABI Member Offsets, Padding and Array Stride

Objective: 
	Analyze how structure member ordering affects memory utilization.
	
typedef struct
{
    uint8_t  id;
    uint32_t tick;
    uint16_t value;
} SampleA;

typedef struct
{
    uint32_t tick;
    uint16_t value;
    uint8_t  id;
} SampleB;

Illustration:
	
	- SampleA - 12 bytes: 
		0	1 	2 	3	4	5	6	7	8	9	10	11
		ID	P   P   P  	T	T	T	T	V	V	P 	P 
		
	- SampleB - 8 bytes: 
		0	1	2	3	4	5	6	7	
		T	T	T	T	V	V	ID	P 
		
	ID = identifier, T = Tick, V = Value, P = padding 
	
	33.3% less structure storage. 
	Measured on the tested host ABI. 
	
Actual output:
	A: offsets=0,4,8 size=12 alignment=4 stride=12
	B: offsets=0,4,6 size=8 alignment=4 stride=8
	Layout checks: PASS


Application: 
	RAM optimization, sensor databases and embedded data structures.