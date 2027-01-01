#ifndef MOCK_STREAM_BUFFER_H
#define MOCK_STREAM_BUFFER_H
#include "FreeRTOS.h"
typedef struct {uint8_t *data;size_t cap,head,n;} StaticStreamBuffer_t;
typedef StaticStreamBuffer_t *StreamBufferHandle_t;
StreamBufferHandle_t xStreamBufferCreateStatic(size_t n,size_t trigger,uint8_t *data,StaticStreamBuffer_t *s);
size_t xStreamBufferSendFromISR(StreamBufferHandle_t s,const void *data,size_t n,BaseType_t *w);
size_t xStreamBufferReceive(StreamBufferHandle_t s,void *data,size_t n,TickType_t wait);
#endif
