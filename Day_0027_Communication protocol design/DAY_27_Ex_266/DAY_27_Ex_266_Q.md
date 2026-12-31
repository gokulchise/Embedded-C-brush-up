Exercise 266 — Capstone: Register-Aware Sensor Peripheral Driver

Objective: 
	Integrate register permissions, W1C event handling, bounded polling and initialization rollback into a reusable sensor driver.

Complete project
ex266/
├── sensor.h
├── sensor.c
├── main.c
├── README.md
└── output.txt


Public APIs
bool Sensor_Init(Sensor *device, unsigned budget);

bool Sensor_Read(Sensor *device, uint16_t *out);

void Sensor_Stop(Sensor *device);


Simulated control register
	-Bit		Field		Access
	0		ENABLE			RW
	4		DATA_READY		W1C
	6		ERROR			W1C
	Others	Reserved		Preserved by simulator
	
Actual verification
	-Operation							Result
	Peripheral initialization			PASSED
	Read before data ready				Rejected
	Read valid sample					3500
	Ready and error flags pending		Error handled
	Output preservation on failure		PASSED
	Peripheral stop						PASSED
	Initialization timeout rollback		PASSED
	
	
Sample=3500; ready, W1C, fault and rollback: PASS