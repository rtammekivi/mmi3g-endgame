#include "slots.h"

typedef int (*SlotReader)(int id, void *p, int n);

int slot_verify(int id, const void *data, int kind, int alt, int size);

int slot_load(int id, void *data, int kind, int alt, SlotReader reader)
{
    int ret;
    int i;
    int n;

    ret = slot_check(id, 1);
    if (ret != 0) {
        if (g_slots[id] != 0) {
            internStarRec_PAL_free(g_slots[id]->name);
            g_slots[id]->name = 0;
        }
        internStarRec_PAL_free(g_slots[id]);
        g_slots[id] = 0;
        return ret;
    }
    if (g_slots[id]->dim[0] == 0) {
        if (g_slots[id] != 0) {
            internStarRec_PAL_free(g_slots[id]->name);
            g_slots[id]->name = 0;
        }
        internStarRec_PAL_free(g_slots[id]);
        g_slots[id] = 0;
        return 8;
    }
    for (i = 1; i < 3; i++)
        if (g_slots[id]->dim[i] != 0) {
            if (g_slots[id] != 0) {
                internStarRec_PAL_free(g_slots[id]->name);
                g_slots[id]->name = 0;
            }
            internStarRec_PAL_free(g_slots[id]);
            g_slots[id] = 0;
            return 8;
        }
    n = g_slots[id]->dim[0];
    if (reader(id, data, n) != n) {
        if (g_slots[id] != 0) {
            internStarRec_PAL_free(g_slots[id]->name);
            g_slots[id]->name = 0;
        }
        internStarRec_PAL_free(g_slots[id]);
        g_slots[id] = 0;
        return 1;
    }
    ret = slot_verify(id, data, kind, alt, 0);
    if (g_slots[id] != 0) {
        internStarRec_PAL_free(g_slots[id]->name);
        g_slots[id]->name = 0;
    }
    internStarRec_PAL_free(g_slots[id]);
    g_slots[id] = 0;
    return ret;
}

int slot_skip(int id)
{
    const int ret = slot_verify(id, 0, 7, 8, 0);

    if (g_slots[id] != 0) {
        internStarRec_PAL_free(g_slots[id]->name);
        g_slots[id]->name = 0;
    }
    internStarRec_PAL_free(g_slots[id]);
    g_slots[id] = 0;
    return ret;
}
