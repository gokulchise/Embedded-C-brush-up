#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { MORE, LINE, OVERFLOW } Result;
typedef struct { char buf[16]; size_t n; bool drop; } Parser;
Result feed(Parser *p, char ch);
#endif
