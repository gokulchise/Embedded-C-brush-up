Exercise 263 — Coherent Split-Counter Reading with Bounded Retries

Objective: 
	Read a 32-bit counter exposed through two separate 16-bit hardware registers.

Reading sequence:
	uint16_t h1 = read_hi(clock);
	uint16_t lo = read_lo(clock);
	uint16_t h2 = read_hi(clock);

Accept the reading only if both high-word values match:
	if (h1 == h2)
	{
		*out = ((uint32_t)h1 << 16U) | lo;
	}

Actual output:
	Coherent=0x1235FFFF; bounded retry: PASS


Explanation: 
	Retry when the high word changes during the read sequence. Limit retry attempts to prevent indefinite blocking.