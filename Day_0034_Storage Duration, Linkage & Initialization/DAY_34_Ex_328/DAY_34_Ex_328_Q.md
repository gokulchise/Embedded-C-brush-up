Exercise 328 — Tentative Definitions and Explicit Initialization

Objective: 
	Understand tentative definitions, external declarations and zero initialization.

File: state.c
int counter;
int counter;
int offset = 5;


File: state.h
extern int counter;
extern int offset;


Explanation: 
	Multiple compatible tentative definitions within the same translation unit can designate the same object. The external declaration in the header does not allocate another object.

Actual output:
	Counter=1 Offset=5; tentative definitions: PASS


The project was compiled with "-fno-common".