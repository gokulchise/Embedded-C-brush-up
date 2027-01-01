#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef enum { EARLY, ALLOWED, LATE } Decision;
Decision window(uint32_t now, uint32_t last);
#endif
