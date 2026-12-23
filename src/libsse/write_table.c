#include "slots.h"

int slot_open(int id, SlotInfo *info, int kind, int alt, int size);
int types_size(int n, const int *types, int *total);
int write_checksum(int id, const void *data);
int mask_range(int type);
int write_nr4(int id, const void *p, int n);
int write_ni2(int id, const void *p, int n);

int write_table(int id, SlotInfo *info, const void *data, const int *types, int n)
{
    int err = 0;
    int size = 0;
    int row;
    int rows;
    const char *p = data;
    int kind;
    int i;

    if (info == 0 || data == 0 || types == 0) {
        internStarRec_PAL_free(g_slots[id]);
        g_slots[id] = 0;
        return 8;
    }
    rows = info->dim[0];
    for (i = 1; i < 3; i++)
        info->dim[i] = 0;
    kind = info->kind;
    if (kind != 10 && kind != 11)
        err = 4;
    if (err == 0)
        err = types_size(n, types, &size);
    if (err == 0)
        err = slot_open(id, info, kind, kind, size);
    if (err == 0) {
        if (g_slots[id]->dim[0] != rows)
            err = 8;
        else
            for (i = 1; i < 3; i++)
                if (g_slots[id]->dim[i] != 0)
                    err = 8;
    }
    if (err == 0) {
        if (write_ni4(id, &n, 1) != 1)
            err = 2;
        else if (kind == 11) {
            unsigned char *tmp = internStarRec_PAL_malloc(n + 1);

            if (tmp == 0)
                err = 6;
            else {
                unsigned char sum = n + ((unsigned int)n >> 8) + ((unsigned int)n >> 16) + ((unsigned int)n >> 24);

                for (i = 0; i < n; i++) {
                    const int t = types[i];

                    tmp[i] = t;
                    sum += t;
                }
                tmp[n] = sum;
                if (write_ni1(id, tmp, n + 1) != n + 1)
                    err = 2;
                internStarRec_PAL_free(tmp);
            }
        } else if (write_ni4(id, types, n) != n)
            err = 2;
    }
    if (err == 0) {
        for (row = 0; row < rows && err == 0; row++)
            for (i = 0; i < n && err == 0; i++) {
                const int type = types[i];
                int count = 1;

                if (mask_range(type)) {
                    i++;
                    count = -types[i];
                }
                switch (type) {
                case 2:
                case 12:
                    if (write_nr4(id, p, count) != count)
                        err = 2;
                    break;
                case 3:
                case 4:
                case 13:
                case 14:
                    if (write_ni4(id, p, count) != count)
                        err = 2;
                    break;
                case 5:
                case 6:
                case 15:
                case 16:
                    if (write_ni2(id, p, count) != count)
                        err = 2;
                    break;
                case 7:
                case 8:
                case 9:
                case 17:
                case 18:
                    if (write_ni1(id, p, count) != count)
                        err = 2;
                    break;
                default:
                    err = 8;
                    break;
                }
                p += mask_b(type) * count;
            }
        if (err == 0)
            err = write_checksum(id, data);
    }
    internStarRec_PAL_free(g_slots[id]);
    g_slots[id] = 0;
    return err;
}
