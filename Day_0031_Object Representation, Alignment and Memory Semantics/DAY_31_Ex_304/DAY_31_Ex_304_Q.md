Exercise 304 — Object Lifetime and Owned Snapshots

Objective: 
	Return an independent object from a function without exposing pointers to expired local variables.

Correct implementation:
typedef struct
{
    char name[12];
    int32_t reading;
} Snapshot;

static Snapshot capture(int32_t reading)
{
    Snapshot local = {"TEMP", reading};

    return local;
}


Application:
Snapshot a = capture(365);

Snapshot b = a;

b.reading = 400;
b.name[0] = 'X';


Actual output:
	Original=TEMP:365; copy=XEMP:400
	Owned snapshot independence: PASS


Explanation: 
	Returning the structure by value produces a valid result independent of the local object's lifetime. Both snapshots contain their own character arrays.