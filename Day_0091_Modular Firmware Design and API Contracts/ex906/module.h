#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef enum { S_OK,S_INVALID,S_STATE,S_EMPTY } Status;
typedef struct { uint16_t low,high; } Config;
typedef struct { uint16_t raw; bool active; } Reading;
typedef struct { Config cfg; Reading latest; bool ready,valid; } Service;
Status service_init(Service *s,Config c);
Status service_feed(Service *s,uint16_t raw);
Status service_read(const Service *s,Reading *out);
Status service_stop(Service *s);
#endif
