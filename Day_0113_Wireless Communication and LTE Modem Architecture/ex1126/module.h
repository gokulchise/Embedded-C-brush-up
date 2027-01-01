#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { OFF,SYNC,SIM,REGISTER,DATA,ONLINE,BACKOFF } State;
typedef enum { NONE, SUCCESS, FAIL, LOST } Event;
typedef struct { State state; uint32_t stamp; } Modem;
bool start(Modem *m,uint32_t now);
State step(Modem *m,uint32_t now,Event e);
#endif
