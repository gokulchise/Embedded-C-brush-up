Exercise 339 — Reallocation and Offset-Based References

Objective: 
	Resize a dynamically allocated buffer without retaining invalid pointers into its previous allocation.
	
typedef struct
{
    uint8_t *data;
    size_t cap;
    size_t offset;

} Buffer;


Safe reallocation:
uint8_t *next = realloc(b->data, cap);

if (!next)
    return false;

b->data = next;
b->cap = cap;


Explanation: 
	Successful realloc() can invalidate pointers into the old allocation. Store offsets and reconstruct references using the new base address.

Actual output:
	Capacity=64 offset=3 value=42; PASS