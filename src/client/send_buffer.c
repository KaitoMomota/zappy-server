#include "client.h"
#include <string.h>
#include <stdlib.h>

void init_send_buffer(send_buffer_t *sendBuffer)
{
    sendBuffer->buffer = calloc(SEND_BUFFER_FIRST_SIZE + 1, sizeof(char));
    sendBuffer->size = 0;
    sendBuffer->maxSize = SEND_BUFFER_FIRST_SIZE;
}

void grow_buffer(send_buffer_t *sendBuffer)
{
    sendBuffer->maxSize *= 2;
    sendBuffer->buffer = realloc(sendBuffer->buffer,
        sendBuffer->maxSize + 1);
    for (int i = sendBuffer->size; i <= sendBuffer->maxSize; i++)
        sendBuffer->buffer[i] = 0;
}

void put_char_inside_buffer(send_buffer_t *sendBuffer, char c)
{
    if (sendBuffer->size >= sendBuffer->maxSize)
        grow_buffer(sendBuffer);
    sendBuffer->buffer[sendBuffer->size] = c;
    sendBuffer->size++;
}

void put_inside_buffer(send_buffer_t *sendBuffer, char *str)
{
    for (; *str; str++)
        put_char_inside_buffer(sendBuffer, *str);
}

void reset_buffer(send_buffer_t *sendBuffer)
{
    if (*sendBuffer->buffer)
        return;
    sendBuffer->buffer -= sendBuffer->size;
    sendBuffer->size = 0;
    memset(sendBuffer->buffer, 0, sendBuffer->maxSize + 1);
}
