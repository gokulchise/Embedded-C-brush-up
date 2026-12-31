Exercise 302 — Semantic Equality Versus Object-Byte Equality

Objective: 
	Compare structures based on meaningful member values rather than their complete byte representations.
	
typedef struct
{
    uint8_t id;
    uint32_t value;
} Sample;


Incorrect general-purpose equality check:
memcmp(&a, &b, sizeof(a)) == 0


Correct semantic comparison:
bool equal(const Sample *a, const Sample *b)
{
    return a->id == b->id &&
           a->value == b->value;
}


Actual output:
	Semantic equality=YES; byte equality=NO
	Member comparison: PASS


Explanation: 
	Structure padding bytes may differ even when every meaningful member has an identical value.