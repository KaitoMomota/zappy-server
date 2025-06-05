#include "client.h"

int get_client_count(client_t *client)
{
    int count = 0;

    for (; client; client = client->next)
        count++;
    return count;
}
