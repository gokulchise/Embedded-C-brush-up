#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { READY,RUNNING,BLOCKED,SUSPENDED } State;
typedef enum { DISPATCH,YIELD,BLOCK,WAKE,SUSPEND,RESUME } Event;
bool transition(State *s,Event e);
#endif
