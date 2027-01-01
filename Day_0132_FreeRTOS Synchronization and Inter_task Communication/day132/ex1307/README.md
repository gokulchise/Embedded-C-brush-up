# Exercise 1307: Static FIFO queue

## Practical question
Send four uint16_t values; reject full queue, drain in FIFO order, reject empty queue.

## Expected kernel demonstration output (not measured here)
FIFO order and full/empty rejection checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
