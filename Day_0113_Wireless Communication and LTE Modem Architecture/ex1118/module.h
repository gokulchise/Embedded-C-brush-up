#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { OTHER, OK, ERROR, EXT_ERROR, REG_LINE } Kind;
Kind classify(const char *s);
#endif
