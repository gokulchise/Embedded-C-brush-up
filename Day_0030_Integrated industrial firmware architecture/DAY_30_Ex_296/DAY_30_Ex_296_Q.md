Exercise 296 — Final Capstone: Integrated Temperature Monitoring Node

Objective: 
	Develop an integrated, modular embedded temperature monitoring and protection application using the C programming methodologies covered throughout the mastery series.
	
1. Application requirements
- Parameter					Configuration
ADC resolution				12 bits
Sensor representation		Fixed-point temperature
Sampling period				100 ms
Maximum measurement age		250 ms
Overtemperature threshold	80°C
Commands					START, STOP, RESET
Telemetry					Six-byte binary frame
Protection					Latched fault
Restart						Explicit RESET and START
Event budget				Two events per iteration
Dynamic allocation			None

2. Complete modular C program

day30/
├── node.h
├── monitor.h
├── monitor.c
├── ex296.c
├── ex296_output.txt
├── README.md
└── verify.sh


- File			Responsibility
node.h			Configuration, conversion, cache, commands, telemetry and event processing
monitor.h		Public monitoring APIs and application context
monitor.c		Application integration and protection logic
ex296.c			Main application and scenario-based verification

3. Software architecture

		ADC acquisition 					Command input 
		( Simulated sensor ) 				( START / STOP / RESET ) 
			|____________________________________|
								|
							Service layer 
				( Conversion . Configuration . Freshness . Command decoding )
								|
							Application supervisor 
				( Fault latching . Restart policy . Cooperative scheduling )
								|
			 ___________________|___________________
			|										|
	Protection output 						Telemetry output 
	( Simulated relay ) 					( Encoder and TX mailbox ) 
	
4. Public application APIs
void Node_Init(Node *n);

bool Node_Config(Node *n, Config c);

bool Node_Due(const Node *n);

bool Node_Sample(Node *n, uint16_t raw);

void Node_Command(Node *n, Command c);

void Node_Poll(Node *n, uint32_t now);

- These APIs isolate the application logic from the hardware acquisition and communication interfaces.

5. Actual application behavior
- Time	Temperature / event			Fault		Relay
0 ms	Startup						Inhibited	OFF
0 ms	42.5°C; RESET and START		Clear		ON
100 ms	125°C						Latched		OFF
200 ms	42.5°C						Latched		OFF
200 ms	START without RESET			Latched		OFF
200 ms	RESET						Clear		OFF
200 ms	START						Clear		ON
450 ms	Measurement stale			Latched		OFF

6. Actual verification output
	Normal -> overtemp -> reset/start -> stale;
	telemetry and event budget: PASS


7. Compilation and execution
Inside the extracted day30 directory:
gcc -std=c11 -Wall -Wextra -Wpedantic \
    -Wconversion -Wshadow -Werror \
    ex296.c monitor.c -o ex296

./ex296


Verify all ten exercises:
sh verify.sh


8. Verification results
- Verification							Result
Configuration validation				PASSED
ADC boundary checks						PASSED
Measurement freshness and rollover		PASSED
Bounded command decoding				PASSED
Fault latching							PASSED
Explicit restart policy					PASSED
Telemetry integrity						PASSED
Partial transmission					PASSED
Event-processing budget					PASSED
Integrated application scenarios		PASSED
Strict compiler warnings				PASSED
AddressSanitizer						PASSED
UndefinedBehaviorSanitizer				PASSED

Implementation notes: 
	All 20 exercises in this batch were actually compiled and executed using GCC 14.2.0. The original exercise titles have been preserved, while detailed requirements and test inputs were selected for these implementations.

- The programs are host simulations. 
- The final capstone uses an ideal linear temperature sensor, externally supplied ADC measurements, simulated protection output and a single-frame telemetry mailbox that rejects newer frames when busy. Physical STM32 acquisition, UART transmission and hardware safety validation remain separate implementation tasks. 
- Keep assertions enabled when running the included tests.