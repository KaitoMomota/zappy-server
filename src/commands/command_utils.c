#include "command_list.h"

int get_command_index_by_id(int id)
{
    for (int i = 0; i < COMMAND_SIZE; i++) {
        if (commands[i].packetId == id)
            return i;
    }
    return -1;
}
