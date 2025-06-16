#include "client.h"

void add_to_inventory(client_t *client, item_type_t itemType,
    int howMuch)
{
    client->inventory[itemType] += howMuch;
}
