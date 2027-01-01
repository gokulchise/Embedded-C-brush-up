# C Programming Mastery — Days 131–132

20 independent FreeRTOS application exercises. API reference: https://github.com/FreeRTOS/FreeRTOS-Kernel (V11.1.0 pinned for reproducibility). Source is newly authored; the upstream kernel is not bundled because network download failed. The supplied mock is deliberately NOT FreeRTOS, not thread-safe, and cannot test scheduler behavior, blocking, priority inheritance, hardware timing or real stack usage.

## Actual FreeRTOS build (Linux / WSL)
Install CMake, GCC, make and git. From the extracted package root:

```sh
git clone --depth 1 --branch V11.1.0 https://github.com/FreeRTOS/FreeRTOS-Kernel.git
cmake -S common -B build-ex1297 -DFREERTOS_KERNEL="$PWD/FreeRTOS-Kernel" -DEXERCISE_DIR="$PWD/day131/ex1297"
cmake --build build-ex1297
timeout 15s ./build-ex1297/exercise
```

Change the exercise path and build directory for each exercise. The CMake configuration targets GCC_POSIX, not STM32. The demo runner creates a static supervisor task and exits the host process on completion. Real kernel build/run was not verified in the authoring environment. Stack sizes are deliberately large for the host; they are not recommended MCU stack budgets. For Cortex-M4, use the matching FreeRTOS port, board-specific startup, clock and interrupt configuration, an appropriate stack budget, and replace the POSIX exit/test runner with a board-specific application. No CubeMX/HAL/LL required by the module code. Never use mock headers for real hardware.

## Host verification

```sh
sh verify.sh
```

17 demos execute against the test double; exercises 1298, 1306 and 1316 are compiled only. The arithmetic test 1299 is a real C computation test, independent of kernel behavior. No physical hardware testing or genuine FreeRTOS execution occurred. All API checks are limited to the modeled sequential contracts; sanitizers apply only to executed host code. Mock stack watermark is a synthetic value. Blocking waits, task creation and priorities are simulated state only. The CMake kernel build is supplied for later local verification, not claimed tested.
