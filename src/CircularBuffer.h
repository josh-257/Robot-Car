#ifndef CIRCULARBUFFER_H
#define CIRCULARBUFFER_H

#include <stdint.h>
#include <stdbool.h>

#define BUFF_SIZE (255+1) //Extra byte used by CircularBuffer_IsFull()

//Select type of data to be stored by circular buffer
typedef uint16_t Item;

struct Circular_Buffer{
    volatile uint32_t head;
    volatile uint32_t tail;
    uint32_t capacity;
    Item *buffer;
};

void CircularBuffer_Init(struct Circular_Buffer *c, Item *buffer, uint32_t bufferSize);
bool CircularBuffer_Put(struct Circular_Buffer *c, Item data);
bool CircularBuffer_Get(struct Circular_Buffer *c, Item *data);
bool CircularBuffer_IsEmpty(struct Circular_Buffer *c);
bool CircularBuffer_IsFull(struct Circular_Buffer *c);
bool CircularBuffer_IsHalfFull(struct Circular_Buffer *c);
void CircularBuffer_Clear(struct Circular_Buffer *c);
bool CircularBuffer_FindMean(struct Circular_Buffer *c, Item *avg);

#ifdef TEST
uint32_t getHead(struct Circular_Buffer *c);
uint32_t getTail(struct Circular_Buffer *c);
Item *getBuff(struct Circular_Buffer *c);
#endif

#endif // CIRCULARBUFFER_H
