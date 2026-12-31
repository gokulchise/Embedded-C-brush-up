Exercise 306 — Capstone: Bounded Portable Diagnostic Record View

Objective: 
	Develop a reusable binary diagnostic record decoder integrating object representation, byte ordering, signed decoding, bounds validation and object lifetime management.

1. Complete project structure
ex306/
├── diagnostic.h
├── diagnostic.c
├── main.c
├── README.md
└── output.txt


2. Binary record format

	Version 		[ 1 byte ] 			{ b. v }
	Sensor ID		[ 1 byte ] 			{ b. v }
	Timestamp 		[ 4 bytes ] 		{ b. v }
	Signed reading 	[ 2 bytes ] 		{ b. v }
	Payload length	[ 1 byte ] 			{ b. v }
	Payload 		[ 3 bytes ] 		{ b. v }
	
	Total frame size [ 12 bytes ] 
	
3. Public interface — diagnostic.h
#ifndef DIAGNOSTIC_H
#define DIAGNOSTIC_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct
{
    uint8_t id;
    uint32_t tick;
    int32_t reading;

    const uint8_t *payload;
    size_t payload_len;

} Diagnostic;

bool Diagnostic_Decode(
    const uint8_t *data,
    size_t length,
    Diagnostic *out);

#endif


4. Decoder implementation — diagnostic.c
#include "diagnostic.h"

bool Diagnostic_Decode(
    const uint8_t *data,
    size_t length,
    Diagnostic *out)
{
    /* Validate complete record */
    if (!data || !out ||
        length < 9U ||
        data[0] != 1U ||
        length - 9U != data[8])
    {
        return false;
    }

    /* Decode big-endian timestamp */
    uint32_t tick =
        ((uint32_t)data[2] << 24U) |
        ((uint32_t)data[3] << 16U) |
        ((uint32_t)data[4] << 8U)  |
        data[5];

    /* Decode signed measurement */
    uint32_t u =
        ((uint32_t)data[6] << 8U) |
        data[7];

    int32_t reading = u <= 32767U
                    ? (int32_t)u
                    : (int32_t)u - 65536;

    /* Construct temporary record */
    Diagnostic temp = {
        data[1],
        tick,
        reading,
        data + 9,
        data[8]
    };

    /* Commit only after validation */
    *out = temp;

    return true;
}


The complete main.c and automated tests are included in the Day 31 package.

5. Actual output
	ID=2 tick=100 reading=-365 payload=AA BB CC
	Bounded decoding and output preservation: PASS


6. Verification
- Test									Result
Valid diagnostic record					PASSED
Big-endian timestamp decoding			PASSED
Negative measurement decoding			PASSED
Payload pointer and length				PASSED
Every truncated frame length			PASSED
Invalid protocol version				PASSED
Invalid payload length					PASSED
NULL pointer rejection					PASSED
Output preservation on failure			PASSED

Important: 
	The decoded payload is a borrowed view into the original input buffer. That buffer must remain alive and unchanged for as long as the payload is used.