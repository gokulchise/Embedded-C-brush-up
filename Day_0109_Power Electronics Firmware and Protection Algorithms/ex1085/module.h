#ifndef EX1085_MODULE_H
#define EX1085_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef enum { CLEAR,UNDER,OVER,TEMP,HARDWARE } Reason;
bool reason(unsigned mask,Reason *out);
#endif
