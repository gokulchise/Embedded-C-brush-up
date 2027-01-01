Exercise 331 — Designated Initialization and Implicit Member Values

Objective: 
	Initialize selected elements of a sensor configuration table.
	
static const Config configs[4] = {
    [1] = {
        .channel  = 1,
        .interval = 100,
        .enabled  = true
    },

    [3] = {
        .channel  = 3,
        .interval = 500
    }
};


-Index		Channel		Interval	Enabled
	0		0			0 ms		No
	1		1			100 ms		Yes
	2		0			0 ms		No
	3		3			500 ms		No
	
- Unspecified members and array elements receive implicit initialization, including zero values for these arithmetic members.

Actual output:
	Designated entries and implicit zero values: PASS