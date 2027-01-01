Exercise 335 — Explicit Reset Domains and Retained-State Validation

Objective: 
	Simulate cold and warm resets while preserving valid retained boot information.
	
typedef struct
{
    uint32_t magic;
    uint32_t boots;
    uint32_t check;
} Retained;


-Reset operation				Boot counter	Pending runtime state
Cold reset							1			Cleared
Warm reset							2			Cleared
Corrupted retained information		1			Cleared

Actual output:
	Cold/warm reset, corrupted retention: PASS


Explanation: 
	Separate runtime state from retained state. Validate retained information before using it after a reset.

Application: 
	STM32 backup SRAM, reset diagnostics and persistent boot counters. 
	This exercise simulates retention using ordinary C objects and a simple integrity check.