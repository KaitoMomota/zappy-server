#include "item.h"
#include "item_definition.h"

const char *get_item_name(item_type_t type)
{
    for (int i = 0; i < ITEM_COUNT; i++) {
        if (items[i].item_type == type)
            return items[i].itemName;
    }
    return 0;
}
