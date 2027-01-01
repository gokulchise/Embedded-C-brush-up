# C Programming Mastery — Days 135–136
20 independent FreeRTOS-compatible exercises. FreeRTOS V11.1.0 pinned; actual kernel build and STM32 hardware execution not verified. Mock headers are intentionally restricted and never for production. Five scheduler/port-dependent demos (1339, 1341, 1342, 1345, 1355) compile only. All others execute pure C or sequential API-double assertions. Static memory budgets exclude port-specific memory and alignment overhead; stack watermark is an estimate, not proof against overflow. Runtime counters are synthetic, not measured target performance.

## Build on Linux / WSL with actual kernel
```sh
git clone --depth 1 --branch V11.1.0 https://github.com/FreeRTOS/FreeRTOS-Kernel.git
cmake -S common -B build-ex1339 -DFREERTOS_KERNEL="$PWD/FreeRTOS-Kernel" -DEXERCISE_DIR="$PWD/day135/ex1339"
cmake --build build-ex1339
timeout 15s ./build-ex1339/exercise
```
Change EXERCISE_DIR for other demos. The shared main terminates a POSIX test process, not MCU firmware. Never use mock headers in target builds. Host verification: `sh verify.sh`.

## STM32 target integration
Use CMSIS scratch drivers and Cortex-M4F FreeRTOS port. Configure stack sizes, interrupt priorities and actual clock sources independently. Watchdog policy must use a single owner and trusted work-completion reports, not merely task scheduling activity. Ex1356 queue producers must capture epoch when work is assigned, and report queue loss via a reliable synchronized mechanism. Drain reports and check loss at the decision boundary; no concurrent loss-before-feed guarantee is established by the mock. Hardware watchdog clock/window and timeout must be validated; failed feed is treated as uncertain, and no software reset clears a latched fault. No physical watchdog refresh or reset performed. Reset streak data is RAM only and requires robust retained storage for reboot use. Real watchdogs reset the MCU when not serviced; examples are logical policies, not safety-rated protection.

References: https://www.freertos.org/Documentation/02-Kernel/02-Kernel-features/09-Memory-management/02-Stack-usage-and-stack-overflow-checking ; https://www.freertos.org/Documentation/02-Kernel/04-API-references/01-Task-creation/03-vTaskDelete ; https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/V11.1.0
