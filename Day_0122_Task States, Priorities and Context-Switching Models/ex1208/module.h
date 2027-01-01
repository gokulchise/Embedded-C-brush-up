#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool preempt(bool running,unsigned current,bool ready,unsigned candidate);
#endif
