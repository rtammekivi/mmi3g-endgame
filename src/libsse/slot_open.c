#include "slots.h"

int slot_open(int id, SlotInfo *info, int kind, int alt, int size)
{
    int ret = slot_check(id, 0);
    int i;
    int bytes;
    int sum;
    int type;
    int n;
    const unsigned char *p;
    char *name;

    if (ret != 0)
        return ret;
    g_slots[id] = 0;
    type = info->kind;
    if (kind != type && alt != type) {
        internStarRec_PAL_free(g_slots[id]);
        g_slots[id] = 0;
        return 8;
    }
    g_slots[id] = internStarRec_PAL_calloc(1, sizeof(SlotHeader));
    if (g_slots[id] == 0)
        return 6;
    info->len = StarRec_PAL_strlen(info->name);
    n = ++info->len;
    g_slots[id]->fc = info->f8;
    g_slots[id]->kind = info->kind;
    g_slots[id]->len = n;
    g_slots[id]->name = 0;
    g_slots[id]->f14 = info->f10;
    g_slots[id]->f18 = info->f14;
    bytes = 0;
    for (i = 0; i < 3; i++) {
        int width;

        g_slots[id]->dim[i] = info->dim[i];
        width = type == 11 ? size : mask_b(type);

        if (width == 0)
            return 8;
        bytes += info->dim[i] * width;
    }
    name = info->name;
    info->name = 0;
    g_slots[id]->magic = 0x0a0d0a00;
    g_slots[id]->bytes = bytes;
    sum = bytes + 0x0a0d0a00;
    p = (unsigned char *)info;
    n = sizeof(SlotInfo);
    for (i = 0; i < n; i++)
        sum += p[i];
    p = (unsigned char *)name;
    n = info->len;
    for (i = 0; i < n; i++)
        sum += p[i];
    g_slots[id]->sum = sum;
    if (write_ni4(id, g_slots[id], 12) != 12)
        return 2;
    if (write_ni1(id, name, info->len) != info->len)
        return 2;
    return 0;
}
