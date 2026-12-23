#include "slots.h"

typedef int (*SlotReader)(int id, void *p, int n);

int read_nr4(int id, void *p, int n);
int read_ni2(int id, void *p, int n);
int slot_load(int id, void *data, int kind, int alt, SlotReader reader);

int read_float_vector(int id, void *data)
{
    return slot_load(id, data, 2, 2, read_nr4);
}

int load_float_vector(int id, const SlotInfo *info, void **data)
{
    void *buf;

    if (info->kind != 2)
        return 8;
    buf = internStarRec_PAL_malloc(info->dim[0] * 4);
    *data = buf;
    if (buf == 0)
        return 6;
    return slot_load(id, buf, 2, 2, read_nr4);
}

int read_int_vector(int id, void *data)
{
    return slot_load(id, data, 3, 4, read_ni4);
}

int load_int_vector(int id, const SlotInfo *info, void **data)
{
    void *buf;

    if (info->kind != 3 && info->kind != 4)
        return 8;
    buf = internStarRec_PAL_malloc(info->dim[0] * 4);
    *data = buf;
    if (buf == 0)
        return 6;
    return slot_load(id, buf, 3, 4, read_ni4);
}

int read_short_vector(int id, void *data)
{
    return slot_load(id, data, 5, 6, read_ni2);
}

int load_short_vector(int id, const SlotInfo *info, void **data)
{
    void *buf;

    if (info->kind != 5 && info->kind != 6)
        return 8;
    buf = internStarRec_PAL_malloc(info->dim[0] * 2);
    *data = buf;
    if (buf == 0)
        return 6;
    return slot_load(id, buf, 5, 6, read_ni2);
}

int read_byte_vector(int id, void *data)
{
    return slot_load(id, data, 7, 8, read_ni1);
}

int load_byte_vector(int id, const SlotInfo *info, void **data)
{
    void *buf;

    if (info->kind != 7 && info->kind != 8)
        return 8;
    buf = internStarRec_PAL_malloc(info->dim[0]);
    *data = buf;
    if (buf == 0)
        return 6;
    return slot_load(id, buf, 7, 8, read_ni1);
}

int read_string(int id, void *data)
{
    return slot_load(id, data, 9, 9, read_ni1);
}

int load_string(int id, const SlotInfo *info, void **data)
{
    void *buf;

    if (info->kind != 9)
        return 8;
    buf = internStarRec_PAL_malloc(info->dim[0]);
    *data = buf;
    if (buf == 0)
        return 6;
    return slot_load(id, buf, 9, 9, read_ni1);
}
