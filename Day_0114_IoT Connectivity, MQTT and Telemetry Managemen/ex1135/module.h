#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint16_t id; bool pending, resend, lost; } Flight;
bool begin(Flight *f,uint16_t id);
void reconnect(Flight *f,bool resumed);
bool acknowledge(Flight *f,uint16_t id);
#endif
