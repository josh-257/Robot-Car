#include "CircularBuffer.h"
#include <string.h>



static struct Circular_Buffer instance;

static uint32_t CircularBuffer_Count(struct Circular_Buffer *c)
{
    return (c->tail + BUFF_SIZE - c->head) % BUFF_SIZE;
}

void CircularBuffer_Init(struct Circular_Buffer *c, Item *buffer)
{
    c->buffer = buffer;
    c->head = 0;
    c->tail = 0;
    memset(c->buffer, 0, BUFF_SIZE * sizeof(Item));
}

bool CircularBuffer_Put(struct Circular_Buffer *c, Item data)
{
    if(CircularBuffer_IsFull(c))
    {
        return false;
    }
    c->buffer[c->tail] = data;
    c->tail = (c->tail + 1) % BUFF_SIZE;
    return true;
} 

bool CircularBuffer_Get(struct Circular_Buffer *c, Item *data)
{
    if(CircularBuffer_IsEmpty(c))
    {
        return false;
    }
    *data = c->buffer[c->head];
    c->head = (c->head + 1) % BUFF_SIZE;
    return true;
}

bool CircularBuffer_IsEmpty(struct Circular_Buffer *c)
{
    return c->head == c->tail;
}

bool CircularBuffer_IsFull(struct Circular_Buffer *c)
{
    uint32_t tail_next = (c->tail + 1) % BUFF_SIZE;
    return tail_next == c->head;
}

bool CircularBuffer_IsHalfFull(struct Circular_Buffer *c)
{
    return CircularBuffer_Count(c) >= BUFF_SIZE / 2;
}

void CircularBuffer_Clear(struct Circular_Buffer *c)
{
    c->head = 0;
    c->tail = 0;
}

bool CircularBuffer_FindMean(struct Circular_Buffer *c, Item *avg)
{
    uint32_t buffCount = CircularBuffer_Count(c), sum = 0;

    if(buffCount == 0)
    {
        return false;
    }

    for(uint32_t i = c->head; i < buffCount; i++)
    {
        sum += c->buffer[i];
    }
    *avg = sum / buffCount;
    return true;
}

//For testing
uint32_t getHead(struct Circular_Buffer *c)
{
    return c->head;
}

uint32_t getTail(struct Circular_Buffer *c)
{
    return c->tail;
}

Item *getBuff(struct Circular_Buffer *c)
{
    return c->buffer;
}

