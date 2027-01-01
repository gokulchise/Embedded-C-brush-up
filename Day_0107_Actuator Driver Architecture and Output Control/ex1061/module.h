#ifndef EX1061_MODULE_H
#define EX1061_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef enum { OFF,FWD,REV } Dir;
typedef struct { Dir actual,want; bool waiting; uint32_t stamp; } Drive;
bool request(Drive *d,Dir want);
Dir step(Drive *d,uint32_t now);
#endif
