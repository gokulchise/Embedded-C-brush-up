#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef enum { OFF, READY, RUN } State;
typedef enum { INIT, START, STOP, DEINIT } Event;
bool transition(State *s, Event e);
#endif
