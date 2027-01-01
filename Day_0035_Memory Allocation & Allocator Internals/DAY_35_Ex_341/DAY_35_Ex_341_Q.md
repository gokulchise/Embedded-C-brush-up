Exercise 341 — Typed Fixed-Block Pool with Bitmap Allocation

Objective: 
	Allocate sensor objects from a fixed-capacity memory pool using a bitmap.
	
typedef struct
{
    int32_t value;

} Sample;

typedef struct
{
    Sample slots[4];
    uint8_t used;

} Pool;

Illustration:

	- Pool full 
		Slot 0 			Slot 1 			Slot 2 			Slot 3 
		USED 			USED 			USED 			USED 
		
	- Release slot 1 
		Slot 0 			Slot 1 			Slot 2 			Slot 3 
		USED 			FREE 			USED 			USED 
		
	- Allocate gain 
		Slot 0 			Slot 1 			Slot 2 			Slot 3 
		USED 			USED 			USED 			USED 
		
Actual output:
	4 slots: full, release, reuse and double-release: PASS


Application: 
	RTOS message objects, sensor records and deterministic embedded memory management.