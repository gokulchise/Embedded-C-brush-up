#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned pending[3],cursor;
}
Service;
bool post(Service *s,unsigned id);
int next(Service *s,unsigned *budget);
#endif
