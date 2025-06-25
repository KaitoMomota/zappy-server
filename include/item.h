#ifndef ITEM_H_
    #define ITEM_H_

    #define ITEM_COUNT 7

enum ItemType {
    LINEMATE = 0,
    DERAUMERE,
    SIBUR,
    MENDIANE,
    PHIRAS,
    THYSTAME,
    FOOD
};

typedef enum ItemType item_type_t;

double get_item_density(enum ItemType type);
int get_item_index_by_name(char *name);
const char *get_item_name(item_type_t type);
int item_to_id(item_type_t itemType);

#endif /* !ITEM_H_ */
