Exercise 336 — Capstone: Immutable Defaults and Isolated Device State

Objective: 
	Develop a reusable multi-instance sensor module with independent configuration, measurement storage and reset operations.

Project structure:
ex336/
├── device.h
├── device.c
├── main.c
├── README.md
└── output.txt


Public APIs:
void Device_Init(Device *d);

bool Device_SetInterval(
    Device *d,
    uint32_t ms);

bool Device_Sample(
    Device *d,
    int32_t value);


Immutable default configuration:
static const Device defaults = {
    100U,
    0,
    false
};


- Each instance receives a separate copy of the defaults.

-Parameter								Device A	Device B
Initial interval						100 ms		100 ms
Configured interval						200 ms		100 ms
Measurement								365			−20
Interval after resetting A				100 ms		100 ms
Measurement valid after resetting A		No			Yes

Actual output:
	A reset; B unchanged; immutable defaults and isolation: PASS


Explanation: 
	Immutable defaults are shared as a configuration template, but mutable device state is stored independently in each instance. Resetting one device does not affect another.