# C Programming Mastery — Days 143–144
20 standalone exercises: debugging, tracing, fault injection and reliability. Shared FreeRTOS V11.1.0 POSIX CMake configuration inherited from Days 141–142. Actual kernel build and STM32 execution are not verified. Host test double is sequential, not a kernel. Exercises 1425 and 1435 compile only; other 18 execute application logic.

## Host verification
Run `sh verify.sh` from extracted package root (GCC, Linux/WSL). Strict compiler warnings, ASan and UBSan enabled for executable tests.

## Actual kernel build (not tested here)
```
git clone --depth 1 --branch V11.1.0 https://github.com/FreeRTOS/FreeRTOS-Kernel.git
cmake -S common -B build-ex1425 -DFREERTOS_KERNEL="$PWD/FreeRTOS-Kernel" -DEXERCISE_DIR="$PWD/day143/ex1425"
cmake --build build-ex1425
timeout 15s ./build-ex1425/exercise
```
Change EXERCISE_DIR as required. Shared main exits a POSIX process, not MCU firmware.

## Scope
Trace timings are synthetic and elapsed intervals must be shorter than a full wrap. Trace events and fault supervisors are serialized; no actual ISR tracing or scheduler instrumentation is installed. Deadline checks count completed jobs only, not hung jobs. The percentile histogram estimates bins, with an unbounded last bin. Startup failure assumes unsuccessful acquisition has no side effects; a cleanup failure means ownership uncertain. Queue recovery requires stopped producer. Actuator backend success must mean confirmed commanded state; failure leaves physical output unknown and may require independent hardware shutdown. No actual device control or safety certification. Fault injection covers only enumerated scenarios, not all hardware faults or concurrent schedules.
