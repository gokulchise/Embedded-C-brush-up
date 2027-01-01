# Exercise 1309: Latest-value overwrite mailbox

## Practical question
Use xQueueOverwrite only with a length-one queue; publish successive ADC values and retrieve the newest.

## Expected kernel demonstration output (not measured here)
Latest measurement: 300

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
