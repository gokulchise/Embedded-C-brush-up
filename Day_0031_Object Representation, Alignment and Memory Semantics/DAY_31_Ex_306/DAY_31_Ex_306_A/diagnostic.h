#ifndef DIAGNOSTIC_H
#define DIAGNOSTIC_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
typedef struct {
    uint8_t id;
    uint32_t tick;
    int32_t reading;
    const uint8_t *payload; /* Borrowed: input must remain alive and unchanged. */
    size_t payload_len;
} Diagnostic;
bool Diagnostic_Decode(const uint8_t *data,size_t length,Diagnostic *out);
#endif
