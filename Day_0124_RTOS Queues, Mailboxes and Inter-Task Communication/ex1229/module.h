#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint16_t value;
    bool full;
    uint32_t lost;
}
Mailbox;
void publish(Mailbox *m,uint16_t v);
bool take(Mailbox *m,uint16_t *out);
#endif
