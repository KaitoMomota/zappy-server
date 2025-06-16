#ifndef ITEM_DENSITY_H_
    #define ITEM_DENSITY_H_

    #include "item.h"

struct item_density_s {
    char *itemName;
    enum ItemType item_type;
    double density;
};
typedef struct item_density_s item_density_t;

static const item_density_t items[ITEM_COUNT] = {
    {"food", FOOD, 0.5},
    {"linemate", LINEMATE, 0.3},
    {"deraumere", DERAUMERE, 0.15},
    {"sibur", SIBUR, 0.1},
    {"mendiane", MENDIANE, 0.1},
    {"phiras", PHIRAS, 0.08},
    {"thystame", THYSTAME, 0.05}
};

#endif /* !ITEM_DENSITY_H_ */
