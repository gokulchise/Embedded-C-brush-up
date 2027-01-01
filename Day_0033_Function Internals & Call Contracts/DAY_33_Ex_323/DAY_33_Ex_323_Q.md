Exercise 323 — Single-Exit Resource Cleanup with goto

Objective: 
	Release all previously acquired resources when an initialization stage fails.
	
	
int *a = NULL;
int *b = NULL;
bool ok = false;

a = malloc(sizeof *a);

if (!a)
    goto cleanup;

b = malloc(sizeof *b);

if (!b)
    goto cleanup;

/* Process data */

ok = true;

cleanup:

free(b);
free(a);

return ok;


Actual output:
	Result=300; live allocations=0
	All cleanup paths: PASS


-Test condition				Remaining allocations
First allocation fails		0
Second allocation fails		0
Successful execution		0

Explanation: 
	A common cleanup section prevents resource leaks and simplifies error-handling paths. 
	Dynamic allocation is used here intentionally for learning resource ownership.