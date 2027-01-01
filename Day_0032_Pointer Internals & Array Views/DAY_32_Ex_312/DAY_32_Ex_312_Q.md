Exercise 312 — Pointer-to-Pointer Cursor Transactions

Objective: 
	Decode 16-bit big-endian values and advance a caller-owned receive-buffer cursor.
	
bool take_u16(
    const uint8_t **cursor,
    size_t *remaining,
    uint16_t *out);


Input:
12 34 AB CD EF


Actual output:
	0x1234
	0xABCD
	Cursor and output preserved on failure: PASS


	- The final byte cannot form another 16-bit value. The failed operation preserves the cursor, remaining count and previous result.

Application: 
	UART, SPI and binary protocol parsing.