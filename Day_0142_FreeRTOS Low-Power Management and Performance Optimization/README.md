# C Programming Mastery — Days 141–142
20 standalone exercises. FreeRTOS V11.1.0 POSIX configuration inherited from Days 139–140. The actual kernel build and STM32 target remain unverified. Host double is sequential and not a kernel. Exercises 1405 and 1415 compile only; remaining exercises execute application logic.

## Host verification
Run `sh verify.sh` from the extracted package root (GCC, Linux/WSL). The script uses strict warnings and AddressSanitizer/UndefinedBehaviorSanitizer for executable tests.

## Actual kernel build (not tested here)
```
git clone --depth 1 --branch V11.1.0 https://github.com/FreeRTOS/FreeRTOS-Kernel.git
cmake -S common -B build-ex1405 -DFREERTOS_KERNEL="$PWD/FreeRTOS-Kernel" -DEXERCISE_DIR="$PWD/day141/ex1405"
cmake --build build-ex1405
timeout 15s ./build-ex1405/exercise
```
Change EXERCISE_DIR for other examples. Shared main exits a POSIX process, not MCU firmware.

## Scope and hardware contracts
Boot examples assume a trusted external authenticator, verified image descriptors and atomic durable metadata transactions, including reservation before launch and confirmation after health checks. No cryptographic verification, flash writing, boot jump, vector-table relocation or actual OTA transport is included. CRC is not authentication. The A/B model assumes confirmed image remains valid and trusted boot metadata cannot be modified by untrusted firmware. Never treat the mock as a real secure boot implementation. Power policy is a serialized model with illustrative thresholds and latency guards, not an actual tickless implementation. Hardware clock recovery, wake source handling, race-free sleep admission, port tick compensation and measured latency/energy need target-specific verification. Profiling assumes intervals shorter than a full counter wrap. Real timing and sleep are not tested.
