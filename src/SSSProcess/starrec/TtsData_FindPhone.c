/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void TtsData_FindPhone(struct TtsData *data, int key, short *first, short *second)
{
    struct PhoneEntry *entry =
        (struct PhoneEntry *)(data->entries + data->index[key & data->mask]);

    *first = *second = 0x7fff;
    while (entry->key != 0) {
        if (entry->key == key) {
            *first = entry->first & 0x7fff;
            *second = entry->second & 0x7fff;
            break;
        }
        entry++;
    }
}

