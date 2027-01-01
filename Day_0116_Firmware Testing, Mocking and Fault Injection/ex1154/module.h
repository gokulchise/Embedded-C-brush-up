#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool fresh(uint32_t now,uint32_t stamp,uint32_t limit);
bool mutant(uint32_t now,uint32_t stamp,uint32_t limit);
#endif
