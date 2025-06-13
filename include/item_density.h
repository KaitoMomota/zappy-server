#ifndef ITEM_DENSITY_H_
    #define ITEM_DENSITY_H_

    #include "item.h"

struct item_density_s {
    enum ItemType item_type;
    double density;
};
typedef struct item_density_s item_density_t;

static const item_density_t item_densities[ITEM_COUNT] = {
    {FOOD, 0.5},
    {LINEMATE, 0.3},
    {DERAUMERE, 0.15},
    {SIBUR, 0.1},
    {MENDIANE, 0.1},
    {PHIRAS, 0.08},
    {THYSTAME, 0.05}
};

#endif /* !ITEM_DENSITY_H_ */
