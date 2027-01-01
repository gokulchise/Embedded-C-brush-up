Exercise 321 — C11 Generic Selection and Typed Dispatch

Objective: 
	Select the correct measurement-processing function based on the argument's data type.
	
#define PRINT(x) _Generic((x), \
    uint16_t: print_u16,        \
    int32_t:  print_i32,        \
    float:    print_float      \
)((x))


Actual output:
	u16=3500
	i32=-365
	float=3.30
	Typed dispatch and single evaluation: PASS


Negative compilation test:
	PRINT((void *)0);


- The compiler correctly rejected this unsupported type.

Explanation: 
	Generic selection happens during compilation. The argument expression is evaluated only when passed to the selected function.