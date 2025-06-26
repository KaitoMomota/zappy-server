#include "item.h"

int item_to_id(item_type_t itemType)
{
    switch (itemType) {
        case FOOD:
            return 0;
        case LINEMATE:
            return 1;
        case DERAUMERE:
            return 2;
        case SIBUR:
            return 3;
        case MENDIANE:
            return 4;
        case PHIRAS:
            return 5;
        case THYSTAME:
            return 6;
    }
    return -1;
}
