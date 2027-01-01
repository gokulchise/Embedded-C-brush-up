#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

enum { N=4, LIMIT=5 };
int choose(const unsigned count[N],unsigned active,unsigned eligible);
bool record_erase(unsigned count[N],unsigned i);
#endif
