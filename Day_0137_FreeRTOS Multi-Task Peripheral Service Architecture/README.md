# C Programming Mastery — Days 137–138
20 independent exercises. FreeRTOS V11.1.0 pinned, inherited POSIX build configuration. Actual kernel compilation/execution and STM32 hardware not verified. Mock declarations and sequential API double are restricted teaching tools, not a production kernel. Ex1365 and 1375 compile only; remaining exercises run pure C or sequential mock checks.

## Build with actual kernel on Linux / WSL (unverified here)
```sh
git clone --depth 1 --branch V11.1.0 https://github.com/FreeRTOS/FreeRTOS-Kernel.git
cmake -S common -B build-ex1365 -DFREERTOS_KERNEL="$PWD/FreeRTOS-Kernel" -DEXERCISE_DIR="$PWD/day137/ex1365"
cmake --build build-ex1365
timeout 15s ./build-ex1365/exercise
```
Change EXERCISE_DIR for other demos. Host test: `sh verify.sh`. The shared main exits a POSIX test process, not MCU firmware.

## Target integration limitations
Use CMSIS scratch drivers and the Cortex-M4F port, never mock headers. All application states are single-owner. Queue messages are copied by value. Only retry reads known to be idempotent (some device reads have side effects). Ex1366 checks deadline at processing time, not hardware interrupt time; quiescence is trusted external confirmation and queue overflow must be reported separately. Ex1376 requires poll on every cycle, fresh samples in chronological order, and trusted trip/healthy inputs; output is logical only, not physical protection. An active trip must preclude restart/reset until cleared. Real actuator writes, independent shutdown, interrupt synchronization, tuning, latency and WCET require target verification. The PI gains are illustrative and assume fixed sample period. 

References: https://www.freertos.org/Documentation/02-Kernel/04-API-references/06-Queues/09-xQueueReceive ; https://en.freertos.org/Documentation/02-Kernel/04-API-references/02-Task-control/03-xTaskDelayUntil ; https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/V11.1.0
