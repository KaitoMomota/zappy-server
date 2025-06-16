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

#endif /* !ITEM_H_ */
