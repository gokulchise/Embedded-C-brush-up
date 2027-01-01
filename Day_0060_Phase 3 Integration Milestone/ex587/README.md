# Exercise 587 — Validated sensor frame and typed measurement

## Question
Implement a four-byte voltage frame decoder: tag 0xA5, high and low voltage bytes, XOR check byte. Accept only 0–5000 mV and preserve the output on failure.

## Explanation
The decoding boundary converts untrusted wire bytes into a semantic measurement. Use explicit shifts rather than casting a byte buffer to a structure: alignment, endianness and padding would otherwise affect portability. Validate the exact length and tag before reading fields, then validate the XOR check and range. Commit the typed result only after every check passes. The XOR detects single-bit corruption but is not a strong integrity or authentication mechanism.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_60.pdf, numbered code listings.
