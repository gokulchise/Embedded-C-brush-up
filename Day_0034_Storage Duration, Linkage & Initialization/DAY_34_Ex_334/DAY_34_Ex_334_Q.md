Exercise 334 — Static Storage and Executable Section Inspection

Objective: 
	Inspect how static-duration objects are represented in an executable.
	
uint32_t initialized = 123U;

uint32_t zero_buffer[64];

const uint32_t table[4] = {
    1, 2, 3, 4
};


Actual ELF symbol inspection:
-Object				Section				Size
initialized			.data				4 bytes
zero_buffer			.bss				256 bytes
table				Read-only data		16 bytes

Inspection commands:
	nm -S exercise
	readelf -SW exercise
	size exercise


Actual output:
	Initialized=123 zero=0 table=4; PASS


- The package includes an inspect.sh script and the generated inspection reports.