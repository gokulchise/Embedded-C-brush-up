# Exercise 1306: Periodic acquisition task with supervisor

## Practical question
Create a static ADC task that publishes five mock samples with a persistent period of ten ticks. Supervisor receives typed records and verifies sequence and logical release phase.

## Expected kernel demonstration output (not measured here)
seq=0 raw=1000 through seq=4 raw=1400

## Verification
Compile-only against the restricted test double: real tasks must execute to verify this example.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
