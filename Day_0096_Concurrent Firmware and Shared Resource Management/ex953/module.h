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
    mtx_t m;
    cnd_t changed;
    bool full,closed;
    unsigned value;
} Mail;
bool init(Mail *q);
bool send(Mail *q,unsigned v);
bool receive(Mail *q,unsigned *out);
void close_mail(Mail *q);
void destroy(Mail *q);
#endif
