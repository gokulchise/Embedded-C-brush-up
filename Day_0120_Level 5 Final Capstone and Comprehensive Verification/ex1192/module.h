#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Action)(void *,unsigned);
typedef enum { READY,FAILED,UNCERTAIN } Result;
Result startup(Action acquire,Action release,void *ctx);
#endif
