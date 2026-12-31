Exercise 284 — Fail-Closed Actuator Command Interlock

Objective: 
	Permit actuator operation only when all required conditions are satisfied.
	
	return command && initialized && fresh && interlock && faults == 0U;


☑ Run command received
☑ System initialized
☑ Measurement fresh
☑ Safety interlock satisfied
☑ No active or latched faults

☑ACTUATOR PERMITTED
   5/5 conditions satisfied


Actual output:
	32 interlock combinations: PASS