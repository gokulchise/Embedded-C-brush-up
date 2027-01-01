#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { DUPLICATE, NEWER, AMBIGUOUS, OLDER } Relation;
Relation relation(uint8_t last,uint8_t incoming);

#endif
