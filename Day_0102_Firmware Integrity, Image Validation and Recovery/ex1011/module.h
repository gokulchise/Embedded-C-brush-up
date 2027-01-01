#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

bool permits(uint32_t floor,uint32_t version);
bool advance(uint32_t *floor,uint32_t version,bool authenticated,bool confirmed);
#endif
