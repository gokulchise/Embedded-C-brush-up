#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef enum { LOW, NEUTRAL, HIGH } Level;
typedef struct { bool active; unsigned count; } Qualifier;
bool sample(Qualifier *q,Level v);
#endif
