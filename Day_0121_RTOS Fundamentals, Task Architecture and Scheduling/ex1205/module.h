#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

int edf(uint32_t now,unsigned ready,const uint32_t deadline[3]);
#endif
