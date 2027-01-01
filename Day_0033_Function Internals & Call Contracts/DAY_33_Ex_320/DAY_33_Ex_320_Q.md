Exercise 320 — Function Pointer Compatibility and Typed Adapters

Objective: 
	Connect two different sensor drivers to a common function-pointer interface without incompatible function-pointer casts.
	
typedef bool (*Read)(
    void *context,
    int32_t *value);
	
Illustration:

				Common application interface 
				  [ Read(context, &value) ]
					 ________|__________
					|					|		
				ADC adapter 		I2C adapter 
					|					|
				ADC driver 			I2C driver 
				
Actual output:
	Driver 0: 1650 mV
	Driver 1: 3300 mV
	Compatible typed adapters: PASS


Explanation: 
	Adapter functions provide a compatible signature while calling the original driver using its proper declared types.