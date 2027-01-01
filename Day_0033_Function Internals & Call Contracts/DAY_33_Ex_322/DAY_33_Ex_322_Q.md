Exercise 322 — Variadic Calls and Default Argument Promotions

Objective: 
	Correctly retrieve promoted argument types inside a variadic function.
	
	
va_list ap;

va_start(ap, schema);

int id          = va_arg(ap, int);
double volts    = va_arg(ap, double);
int32_t reading = va_arg(ap, int32_t);

va_end(ap);


-Passed type		Variadic argument type on tested host
uint8_t				int
uint16_t			int
float				double
int32_t				int32_t
double				double

Actual output:
	ID=2 Voltage=3.30 Reading=-365
	Variadic promotions and schema checks: PASS


Explanation: 
	The va_arg() retrieval type must match the argument's promoted type. Variadic functions cannot independently verify the number or types of supplied arguments.