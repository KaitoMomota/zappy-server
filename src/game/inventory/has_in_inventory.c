#include "utilitary.h"
#include "client.h"

int has_in_inventory(client_t *client, item_type_t itemType,
    int howMuch)
{
    return client->inventory[itemType] >= howMuch;
}
