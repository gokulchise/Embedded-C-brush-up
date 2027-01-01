#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef enum { NONE, SHORT, LONG } Event;
typedef struct { bool down, emitted; uint32_t start; } Button;
Event feed(Button *b, bool pressed, uint32_t now);
#endif
