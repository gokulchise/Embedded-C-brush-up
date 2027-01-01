#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { bool eligible,confirmed; uint32_t version; } Slot;
int select_slot(const Slot s[2],uint32_t floor);
#endif
