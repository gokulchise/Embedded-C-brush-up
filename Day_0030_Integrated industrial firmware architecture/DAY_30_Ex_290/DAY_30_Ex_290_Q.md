Exercise 290 — Bounded Command Decoding and Typed Dispatch

Objective: 
	Convert received command strings into strongly defined command identifiers.
	
typedef enum
{
    CMD_START,
    CMD_STOP,
    CMD_RESET,
    CMD_UNKNOWN

} Command;


- Received command		Decoded identifier
	START					CMD_START
	STOP					CMD_STOP
	RESET					CMD_RESET
	STARTX					CMD_UNKNOWN
	ST						CMD_UNKNOWN

Actual output:
	Exact bounded commands and typed dispatch: PASS


Application: 
	UART command-line interfaces and industrial device control.