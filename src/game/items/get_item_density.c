#include "item_definition.h"

// Returns -1 if item density couldn't be found (shouldn't be happening)
double get_item_density(item_type_t type)
{
    for (int i = 0; i < ITEM_COUNT; i++) {
        if (items[i].item_type == type)
            return items[i].density;
    }
    return -1.0;
}
