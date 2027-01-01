# Exercise 1316: Three-task sensor-to-telemetry pipeline

## Practical question
Create producer and processing tasks plus supervisor consumer. Use two static length-four queues and finite blocking timeouts. Send 16 mock samples, preserve order and verify calibrated output.

## Expected kernel demonstration output (not measured here)
16 ordered telemetry records checked

## Verification
Compile-only against the restricted test double: real tasks must execute to verify this example.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
