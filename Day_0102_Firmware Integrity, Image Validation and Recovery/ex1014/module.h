#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { unsigned slot; uint32_t token; bool trial,confirmed; } Boot;
bool confirm(Boot *b,unsigned slot,uint32_t token,bool healthy);
#endif
