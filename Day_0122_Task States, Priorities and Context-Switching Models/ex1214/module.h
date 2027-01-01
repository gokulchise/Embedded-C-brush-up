#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned depth; bool pending; } Lock;
bool lock(Lock *s);
bool request(Lock *s);
bool unlock(Lock *s,bool *dispatch);
#endif
