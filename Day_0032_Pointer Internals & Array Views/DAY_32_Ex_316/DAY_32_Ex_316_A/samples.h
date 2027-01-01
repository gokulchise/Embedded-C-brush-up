#ifndef SAMPLES_H
#define SAMPLES_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef struct {const uint16_t *data;size_t capacity,frames,channels;} SampleView;
bool Sample_Average(SampleView v,size_t channel,uint16_t *out);
#endif
