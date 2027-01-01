# Exercise 1298: Task parameter lifetime and handoff

## Practical question
Pass a static context to a worker. Worker computes a value and publishes it through a one-element queue. Supervisor blocks with finite timeout.

## Expected kernel demonstration output (not measured here)
ADC result: 1650 mV

## Verification
Compile-only against the restricted test double: real tasks must execute to verify this example.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
