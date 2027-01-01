Exercise 317 — Function Arguments and Structure Return

Objective: 
	Understand how structures are passed to functions and returned by value.
	
typedef struct
{
    int32_t value;
    const char *label;
} Sample;

static Sample adjust(Sample s)
{
    if (s.value <= INT32_MAX - 10)
        s.value += 10;

    return s;
}


Actual output:
	Original=365 Returned=375
	Value semantics and shared pointer member: PASS


Explanation: 
	C passes arguments by value. Modifying the local structure does not modify the caller's structure. 
	However, pointer members are copied as pointer values, not as independent copies of their referenced objects.