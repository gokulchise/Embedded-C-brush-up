Exercise 293 — Backpressure-Aware Transmit Mailbox

Objective: 
	Maintain a pending telemetry frame when the communication interface cannot immediately accept all bytes.
	
typedef struct
{
    uint8_t data[FRAME_SIZE];
    size_t sent;
    bool busy;

} Mail;


Explanation: 
	Preserve unsent bytes, handle partial transmission and reject new frames while the mailbox is occupied.

Actual output:
	Zero progress, partial writes, busy rejection: PASS