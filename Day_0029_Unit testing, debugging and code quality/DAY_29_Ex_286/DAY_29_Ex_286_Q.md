Exercise 286 — Capstone: Latched-Fault Motor Permission Supervisor

Objective: 
	Integrate fault qualification, fault latching, freeze-frame capture and actuator permission control.

- Application architecture

				Sensor measurement and interlock inputs
									|
						Fault qualification
									|	
					Active and latched fault management
									|
					First-fault diagnostic capture
									|
					Motor permission supervisor
									|
						Simulated motor output


Actual application verification:

-Condition								Motor permission
Startup without valid measurement			OFF
Valid measurement and run command			ON
Three consecutive abnormal samples			OFF
Fault recovered but still latched			OFF
Fault history cleared						OFF
New run command								ON


Startup inhibited; trip latched; clear then new command: PASS