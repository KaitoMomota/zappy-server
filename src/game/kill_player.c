#include "command.h"
#include "event_queue.h"
#include "utilitary.h"
#include <string.h>
#include "poll_manager.h"

void kill_player(poll_manager_t *pm, client_t *client)
{
    clear_client_events(client);
    client->sendBuffer.buffer -= client->sendBuffer.size;
    client->sendBuffer.size = 0;
    memset(client->sendBuffer.buffer, 0, client->sendBuffer.maxSize + 1);
    client_send(pm, client, DEAD_ID, 0);
    lock_event_queue(client->eventQueue);
    lock_event_queue(client->permanentEventQueue);
    client->isDead = 1;
}
