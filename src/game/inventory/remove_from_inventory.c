#include "utilitary.h"
#include "client.h"

void remove_from_inventory(client_t *client, item_type_t itemType,
    int howMuch)
{
    client->inventory[itemType] -= MAX(howMuch, 0);
}
