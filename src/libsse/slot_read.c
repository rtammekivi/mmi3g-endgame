#include "slots.h"

int slot_check(int id, int used)
{
    if (id < 0)
        return 5;
    if (id > 63)
        return 5;
    if (used != 0 && g_slots[id] == 0)
        return 5;
    return 0;
}

int slot_read(int id, SlotInfo *info)
{
    int tag;
    int bytes;
    int check;
    int sum;
    int i;
    int n;
    int size;
    const unsigned char *p;
    char *name;
    int ret = slot_check(id, 0);

    if (ret != 0)
        return ret;
    g_slots[id] = 0;
    if (read_i4(id, &tag) != 1)
        return 9;
    if ((tag & ~0xff) != 0x0a0d0a00)
        return 7;
    if (tag == (tag & ~0xff)) {
        size = sizeof(SlotInfo);
        if (read_ni4(id, info, 9) != 9)
            return 1;
        if (read_i4(id, &bytes) != 1)
            return 1;
        if (read_i4(id, &check) != 1)
            return 1;
        g_slots[id] = internStarRec_PAL_calloc(1, sizeof(SlotHeader));
        if (g_slots[id] == 0)
            return 6;
        name = internStarRec_PAL_calloc(info->len, 1);
        if (name == 0) {
            internStarRec_PAL_free(g_slots[id]);
            g_slots[id] = 0;
            return 1;
        }
        if (read_ni1(id, name, info->len) != info->len) {
            internStarRec_PAL_free(name);
            name = 0;
            internStarRec_PAL_free(g_slots[id]);
            g_slots[id] = 0;
            return 1;
        }
        sum = tag;
        sum += bytes;
        p = (unsigned char *)info;
        for (i = 0; i < size; i++)
            sum += p[i];
        p = (unsigned char *)name;
        n = info->len;
        for (i = 0; i < n; i++)
            sum += p[i];
        if (sum != check) {
            internStarRec_PAL_free(name);
            name = 0;
            internStarRec_PAL_free(g_slots[id]);
            g_slots[id] = 0;
            return 3;
        }
        info->name = name;
        g_slots[id]->magic = tag;
        g_slots[id]->name = name;
        g_slots[id]->bytes = bytes;
        g_slots[id]->sum = sum;
        g_slots[id]->len = info->len;
        g_slots[id]->fc = info->f8;
        g_slots[id]->kind = info->kind;
        g_slots[id]->f14 = info->f10;
        g_slots[id]->f18 = info->f14;
        for (i = 0; i < 3; i++)
            g_slots[id]->dim[i] = info->dim[i];
    } else {
        internStarRec_PAL_free(info->name);
        info->name = 0;
        internStarRec_PAL_free(g_slots[id]);
        g_slots[id] = 0;
        return 4;
    }
    return 0;
}
