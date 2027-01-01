#ifndef EX1062_MODULE_H
#define EX1062_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { unsigned count; bool fault; } Feedback;
bool sample(Feedback *s,bool command,bool actual);
bool reset(Feedback *s,bool command,bool actual);
#endif
