# C Programming Mastery — Days 133–134

20 independent FreeRTOS API projects. FreeRTOS-Kernel V11.1.0 is the pinned dependency; the upstream download failed (DNS/network unavailable). The shared CMake configuration targets Linux GCC_POSIX and is not verified against the actual kernel. Timer and barrier examples require a real scheduler. ISR adapters require actual hardware integration; their mock tests do not run an ISR or model wakeups, preemption or interrupt priorities. Do not deploy mock headers.

## Build a kernel demo on Linux / WSL

```sh
git clone --depth 1 --branch V11.1.0 https://github.com/FreeRTOS/FreeRTOS-Kernel.git
cmake -S common -B build-ex1317 -DFREERTOS_KERNEL="$PWD/FreeRTOS-Kernel" -DEXERCISE_DIR="$PWD/day133/ex1317"
cmake --build build-ex1317
timeout 15s ./build-ex1317/exercise
```

Change the exercise path for other programs. The shared supervisor exits the POSIX process at completion. Timer command acceptance is not execution; timer callbacks must not block. The demo assertions intentionally fail on unexpected queue saturation; production firmware requires explicit overload recovery rather than aborting.

## Host checks

`sh verify.sh` runs the 10 executable host examples and compiles the 10 scheduler/daemon-dependent examples (1317–1322, 1325–1326, 1331–1332). The real source branch is also compile-checked against mock declarations during authoring, not genuine FreeRTOS headers. Mock notification pending semantics and stream buffer are intentionally restricted. No scheduler, blocking, priority inheritance, real interrupt, DMA or hardware timing verification.

## STM32F407 integration notes

Use the Cortex-M4F FreeRTOS port and CMSIS register-level drivers. Configure NVIC priorities consistently with configMAX_SYSCALL_INTERRUPT_PRIORITY and configPRIO_BITS; only interrupts at permitted priorities may call FromISR APIs. Initialize BaseType_t woken=pdFALSE at ISR entry; pass the same pointer across all ISR-safe calls; use the port-specific yield macro at exit. Clear actual peripheral interrupt flags as required by the reference manual. Create queues and tasks before enabling interrupts. ISR wrappers in this package do not access any physical registers.

For DMA exercise 1336, the task must use a dedicated notification slot (default index here), queue capacity four, and serialized state transitions. It must check notification loss before publishing externally or starting a new transfer, and repeat service if more work arrives during the bounded drain. Queue-loss reporting is a logical fault, not a physical DMA stop. The hardware backend must quiesce old transfers and interrupts, drain stale completion records and synchronize buffer ownership before reconciliation or reuse. Generation tokens must be captured at transfer submission and carried unchanged by the backend. The example does not guarantee safe concurrent recovery or loss-before-publication ordering without target-side integration. A real ISR must not be invoked from the POSIX task runner.

References: https://www.freertos.org/Documentation/02-Kernel/04-API-references/12-Event-groups-or-flags/06-xEventGroupSetBitsFromISR ; https://www.freertos.org/Documentation/02-Kernel/04-API-references/06-Queues/04-xQueueSendFromISR ; https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/V11.1.0
