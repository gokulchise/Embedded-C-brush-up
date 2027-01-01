# C Programming Mastery — Days 139–140
20 independent exercises. FreeRTOS V11.1.0 pinned, inherited POSIX build configuration. Actual kernel compilation/execution and STM32 hardware not verified. Mock declarations and sequential API double are restricted teaching tools, not a production kernel. Ex1385 and 1395 compile only; remaining exercises run pure C or sequential mock checks.

## Build with actual kernel on Linux / WSL (unverified here)
```sh
git clone --depth 1 --branch V11.1.0 https://github.com/FreeRTOS/FreeRTOS-Kernel.git
cmake -S common -B build-ex1385 -DFREERTOS_KERNEL="$PWD/FreeRTOS-Kernel" -DEXERCISE_DIR="$PWD/day139/ex1385"
cmake --build build-ex1385
timeout 15s ./build-ex1385/exercise
```
Change EXERCISE_DIR for other demos. Host test: `sh verify.sh`. The shared main exits a POSIX test process, not MCU firmware.

## Target integration limitations
Use CMSIS scratch drivers and Cortex-M4F port, not mock headers. No physical sockets, MQTT wire protocol, modem, TLS, authentication, or flash drivers are implemented. The AT classifier assumes known modem grammar; a command-specific +CEREG reply may require different routing. Ex1386 is a generic ACK outbox (not MQTT QoS compliance), RAM only, one owner, unique message IDs per connection; backend must associate replies with the correct connection and send after begin or disconnect on uncertainty. Retries can duplicate deliveries. Ex1396 assumes independent erase units, atomic byte writes, atomic erase, erased bytes 0xff, nonwrapping revision, and no post-commit flash failure. It cannot guarantee physical flash safety, endurance, authentication or all corruption detection; actual erase/program granularity, cache, voltage, ECC and torn-write behavior must be checked against the device. The CRC is error detection, not authentication. If no record validates, the caller must apply a deliberate recovery policy, not silently assume factory defaults. Do not deploy these as safety-critical firmware without target validation.
