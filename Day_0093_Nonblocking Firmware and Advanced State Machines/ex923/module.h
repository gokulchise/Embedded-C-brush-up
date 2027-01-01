#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef enum { OFF, RUN, PAUSE, FAULT } State;
typedef enum { START, SUSPEND, RESUME, STOP, TRIP, RESET } Event;
State dispatch(State s, Event e);
#endif
