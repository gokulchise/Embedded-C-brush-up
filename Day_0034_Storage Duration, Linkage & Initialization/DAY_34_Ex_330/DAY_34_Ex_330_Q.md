Exercise 330 — Static Initializers and Address Constants

Objective: 
	Initialize a static lookup table containing object pointers and function pointers.
	
static const uint16_t readings[] = {
    100, 200, 300
};

typedef struct
{
    const uint16_t *p;
    uint16_t (*read)(const uint16_t *);
} Entry;

static const Entry entry = {
    &readings[1],
    read_value
};


Actual output:
	Static address constants: value=200; PASS


Explanation: 
	Static initializers can contain valid address constants, enabling compile-time initialization of driver and callback tables.