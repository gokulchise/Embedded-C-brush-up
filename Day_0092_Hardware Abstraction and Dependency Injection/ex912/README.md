# Exercise 912: SPI transaction cleanup

## Question and requirements
Assert chip select, transfer one byte and always attempt deselection after successful selection; distinguish cleanup failure.

## Solution
See module.h (interface), module.c (implementation), main.c (test application).

## Contract
Use initialized objects, valid pointer extents and serialized access. No ISR/thread safety is provided. Callbacks must obey their documented contracts. Cleanup failure leaves hardware state uncertain; a higher layer must recover. Output and backend pointers must be valid.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise`. See output.txt for recorded result. Assertions must remain enabled.
