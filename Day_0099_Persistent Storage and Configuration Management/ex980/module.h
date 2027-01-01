#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

typedef enum { SAME, NEWER, OLDER, AMBIGUOUS } Order;
Order compare(uint8_t a,uint8_t b);
#endif
