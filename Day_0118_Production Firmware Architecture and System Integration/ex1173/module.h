#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { INVALID,UNKNOWN,DEGRADED,HEALTHY } Health;
Health summary(unsigned required,unsigned known,unsigned good);
#endif
