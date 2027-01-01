#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { bool active, latched; } Inhibit;
void update(Inhibit *s,bool fault);
bool acknowledge(Inhibit *s);
bool permitted(const Inhibit *s);
#endif
