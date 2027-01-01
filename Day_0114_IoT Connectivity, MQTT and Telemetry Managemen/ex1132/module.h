#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { MORE, PACKET, CLOSE } Result;
typedef struct { uint8_t data[34]; size_t n, target; bool failed; } Parser;
Result feed(Parser *p,uint8_t b);
#endif
