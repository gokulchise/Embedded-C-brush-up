Exercise 311 — Pointer Tables and Const-Qualified Access Paths

Objective: 
	Build a read-only lookup interface for multiple sensor variables.
	
const int *const table[] = {
    &temperature,
    &voltage,
    &reference
};


-Declaration			Meaning
const int *p			Cannot modify the integer through p
int *const p			Cannot reassign p
const int *const p		Both restrictions apply

Actual output:
	Temperature=400
	Const access paths and bounds: PASS


Explanation: 
	Const qualification controls permitted access through a particular pointer. An originally mutable object can still change through another writable alias.