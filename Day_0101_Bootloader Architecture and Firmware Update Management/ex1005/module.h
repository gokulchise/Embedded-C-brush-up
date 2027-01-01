#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { uint32_t magic, inverse; } Request;
void set_request(Request *r);
bool consume(Request *r);
#endif
