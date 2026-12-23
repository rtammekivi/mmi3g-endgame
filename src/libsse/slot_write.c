#include "slots.h"

typedef int (*SlotWriter)(int id, const void *p, int n);

int slot_open(int id, SlotInfo *info, int kind, int alt, int size) __asm__("FUN_000329b8");
int write_checksum(int id, const void *data);

int slot_write(int id, SlotInfo *info, const void *data, int kind, int alt, SlotWriter writer)
{
    int i;
    int n;
    int ret;

    for (i = 1; i < 3; i++)
        info->dim[i] = 0;
    ret = slot_open(id, info, kind, alt, 0);
    if (ret != 0) {
        internStarRec_PAL_free(g_slots[id]);
        g_slots[id] = 0;
        return ret;
    }
    if (g_slots[id]->dim[0] == 0) {
        internStarRec_PAL_free(g_slots[id]);
        g_slots[id] = 0;
        return 8;
    }
    for (i = 1; i < 3; i++)
        if (g_slots[id]->dim[i] != 0) {
            internStarRec_PAL_free(g_slots[id]);
            g_slots[id] = 0;
            return 8;
        }
    n = g_slots[id]->dim[0];
    if (writer(id, data, n) != n) {
        internStarRec_PAL_free(g_slots[id]);
        g_slots[id] = 0;
        return 2;
    }
    ret = write_checksum(id, data);
    internStarRec_PAL_free(g_slots[id]);
    g_slots[id] = 0;
    return ret;
}
