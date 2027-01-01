#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool wait_bits(unsigned *flags,unsigned mask,bool all,bool consume,unsigned *out);
#endif
