#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include <threads.h>
#include <limits.h>
typedef struct
{
    mtx_t locks[2];
    unsigned balance[2];
} Bank;
bool init(Bank *b);
void transfer(Bank *b,unsigned from,unsigned amount);
void destroy(Bank *b);
#endif
