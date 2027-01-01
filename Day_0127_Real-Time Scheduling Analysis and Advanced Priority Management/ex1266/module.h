#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned c,d,t,b;
}
Task;
bool analyze(const Task task[3],unsigned response[3]);
#endif
