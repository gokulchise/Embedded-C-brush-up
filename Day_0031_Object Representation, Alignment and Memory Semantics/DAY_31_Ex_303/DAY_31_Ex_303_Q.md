Exercise 303 — Effective Type and Typed Allocated Storage

Objective: 
	Establish the effective type of allocated memory and access it through a compatible pointer.
	
typedef struct
{
    uint32_t tick;
    int32_t reading;
} Sample;


Core implementation:
const Sample source = {100U, -365};

void *storage = malloc(sizeof(source));

if (storage == NULL)
    return EXIT_FAILURE;

memcpy(storage, &source, sizeof(source));

Sample *sample = storage;

sample->reading = 400;

free(storage);


Actual output:
	Typed allocation: tick=100 reading=400
	Effective type and ownership: PASS


Explanation: 
	Copying a typed object into allocated storage using memcpy() establishes its effective type for subsequent compatible accesses under the C11 rules.

- Dynamic allocation is intentionally used in this exercise to demonstrate effective type and ownership.