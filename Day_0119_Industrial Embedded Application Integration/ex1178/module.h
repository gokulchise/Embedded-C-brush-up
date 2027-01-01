#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { OFF,READY,RUNNING,FAULT } Mode;
typedef enum { READ,CONFIG,START,STOP,RESET } Command;
bool allowed(Mode mode,Command cmd,bool healthy);
#endif
