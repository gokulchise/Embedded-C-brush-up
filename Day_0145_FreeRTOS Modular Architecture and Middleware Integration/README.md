# Days 145–146: Modular middleware and distributed communication
20 independent exercises. Run `sh verify.sh` in Linux/WSL with GCC. 1445 and 1455 are compile-only scheduler demos; 18 others run with a restricted sequential FreeRTOS API double, ASan and UBSan. Actual kernel and MCU are unverified.

## Optional real kernel build (inherited, untested)
```
git clone --depth 1 --branch V11.1.0 https://github.com/FreeRTOS/FreeRTOS-Kernel.git
cmake -S common -B build-ex1445 -DFREERTOS_KERNEL="$PWD/FreeRTOS-Kernel" -DEXERCISE_DIR="$PWD/day145/ex1445"
cmake --build build-ex1445
timeout 15s ./build-ex1445/exercise
```

## Scope
Serialized service models, not thread-safe arbitrary callers. Request/reply service has sole response producer; backend failure is side-effect-free and callbacks do not reenter. Cancellation does not abort hardware. Modbus exercises cover only frame CRC and selected PDU logic; CAN routing uses an illustrative ID map, not CANopen. RS485 timing is synthetic; real transceiver control and hardware TC verification are required. Distributed health assumes ordered monotonic time and elapsed intervals shorter than one wrap; node sequence admission assumes fewer than 128 missed sequence increments and external session identity. Queue loss must be synchronized with the consumer; external hardware interlock and actual sensor validation are not provided. No real network or industrial safety certification.
