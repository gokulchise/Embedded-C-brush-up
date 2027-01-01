#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef enum { NONE, URGENT, ORDINARY } Choice;
typedef struct { unsigned streak; } Policy;
Choice choose(Policy *p,bool urgent,bool ordinary);
#endif
