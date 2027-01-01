#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum
{
    ACYCLIC,CYCLE,INVALID
}
Result;
Result detect(const int owner[4]);
#endif
