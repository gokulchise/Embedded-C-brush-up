#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { OFF,READY,RUNNING,FAULT } State;
typedef enum { INIT,START,STOP,FAIL,RESET } Event;
bool transition(State *s,Event e);
#endif
