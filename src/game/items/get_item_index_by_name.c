#include <string.h>
#include "item_definition.h"

// Returns -1 if not found
int get_item_index_by_name(char *name)
{
    for (int i = 0; i < ITEM_COUNT; i++) {
        if (!strcmp(items[i].itemName, name))
            return i;
    }
    return -1;
}
