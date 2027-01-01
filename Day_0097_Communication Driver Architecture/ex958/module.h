#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { CAP=8 };
typedef struct { uint8_t a[CAP]; size_t n; bool dropping; } Line;
typedef enum { MORE, LINE, DROPPED } Result;
Result feed(Line *s, uint8_t b, size_t *len);

#endif
