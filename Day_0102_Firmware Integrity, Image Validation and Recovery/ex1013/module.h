#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { unsigned left; } Trial;
bool reserve(Trial *t,bool commit_ok);
#endif
