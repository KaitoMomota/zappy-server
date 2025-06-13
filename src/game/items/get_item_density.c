#include "item_density.h"

// Returns -1 if item density couldn't be found (shouldn't be happening)
double get_item_density(item_type_t type)
{
    for (int i = 0; i < ITEM_COUNT; i++) {
        if (item_densities[i].item_type == type)
            return item_densities[i].density;
    }
    return -1.0;
}
