Exercise 301 — Portable Signed Wire Decoding Without Narrowing Traps

Objective: 
	Decode a signed, two's-complement, big-endian 16-bit measurement without implementation-defined signed narrowing.

Input:
uint8_t data[] = {0xFE, 0x93};


Implementation:
static int32_t decode_i16be(const uint8_t data[2])
{
    uint32_t u = ((uint32_t)data[0] << 8U)
               | data[1];

    return u <= 32767U
         ? (int32_t)u
         : (int32_t)u - INT32_C(65536);
}


-Wire representation		Decoded value
	00 00					0
	7F FF					32767
	80 00					−32768
	FE 93					−365
	FF FF					−1
	
	
Actual output:
	FE 93 -> -365
	All 65536 encodings: PASS


Application: 
	UART, I2C, SPI, Modbus and signed sensor measurement decoding.