#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include <threads.h>
#include <limits.h>
typedef struct
{
    atomic_bool full;
    uint32_t data;
} Mail;
bool send(Mail *m,uint32_t data);
bool receive(Mail *m,uint32_t *out);
#endif
