#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool may_feed(unsigned votes,bool fresh,bool output_known,bool critical);
#endif
