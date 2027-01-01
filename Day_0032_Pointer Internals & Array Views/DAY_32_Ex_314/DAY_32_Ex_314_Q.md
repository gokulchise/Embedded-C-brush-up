Exercise 314 — Typed Callback Context and Registration Lifetime

Objective: 
	Register a sensor callback together with a typed context object.
	
typedef struct
{
    int32_t last;
    uint32_t count;
} Stats;

typedef void (*Callback)(Stats *, int32_t);


Actual output:
	Last=400 Count=2
	Typed callback lifetime: PASS


Explanation: 
	The context object must remain alive throughout its registration period. Unregister the callback before its context goes out of scope.

- The implementation also rejects duplicate registration and recursive dispatch.