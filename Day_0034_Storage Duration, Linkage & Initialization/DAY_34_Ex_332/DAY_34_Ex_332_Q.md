Exercise 332 — Compound Literals and Storage Duration

Objective: 
	Understand the lifetime of compound literals declared at file scope and block scope.
	
typedef struct
{
    int value;
} Sample;

static const Sample *const persistent =
    &(const Sample){100};

static Sample snapshot(void)
{
    const Sample *p = &(const Sample){200};

    return *p;
}


Explanation: 
	The file-scope compound literal has static storage duration. The block-scope compound literal has automatic storage duration in C11. Returning a structure value avoids retaining a pointer to an expired object.

Actual output:
	Static compound literal and owned snapshot: PASS