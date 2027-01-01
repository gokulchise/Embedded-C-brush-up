#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef enum { IDLE, WAIT, DONE, TIMEOUT } State;
typedef struct { State state; uint32_t start, duration; } Job;
bool start(Job *j, uint32_t now, uint32_t duration);
State poll(Job *j, uint32_t now, bool complete);
#endif
