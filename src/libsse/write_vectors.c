#include "slots.h"

typedef int (*SlotWriter)(int id, const void *p, int n);

int write_nr4(int id, const void *p, int n);
int write_ni2(int id, const void *p, int n);
int slot_write(int id, SlotInfo *info, const void *data, int kind, int alt, SlotWriter writer);

int write_float_vector(int id, SlotInfo *info, const void *data)
{
    return slot_write(id, info, data, 2, 2, write_nr4);
}

int write_int_vector(int id, SlotInfo *info, const void *data)
{
    return slot_write(id, info, data, 3, 4, (SlotWriter)write_ni4);
}

int write_short_vector(int id, SlotInfo *info, const void *data)
{
    return slot_write(id, info, data, 5, 6, write_ni2);
}

int write_byte_vector(int id, SlotInfo *info, const void *data)
{
    return slot_write(id, info, data, 7, 8, (SlotWriter)write_ni1);
}

int write_string(int id, SlotInfo *info, const char *s)
{
    info->dim[0] = StarRec_PAL_strlen(s) + 1;
    return slot_write(id, info, s, 9, 9, (SlotWriter)write_ni1);
}
