#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t stamp,misses;
    bool pending,reported;
}
Job;
void release(Job *j,uint32_t now);
void poll(Job *j,uint32_t now);
void finish(Job *j,uint32_t now);
#endif
