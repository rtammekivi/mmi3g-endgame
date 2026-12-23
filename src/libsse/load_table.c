#include "slots.h"

void slot_free(int id);
int slot_types(int id, int kind, int *count, int **types, int *size);
int slot_verify(int id, const void *data, int kind, int alt, int size);
int read_row(int id, int n, const int *types, const int *offsets, char *out, char *row);

int load_table(int id, const SlotInfo *info, int *n, void **data, int **types)
{
    int err = 0;
    int size;
    int count;
    int *stored;
    int kind;
    int rows;
    char *buf;
    int i;

    count = 0;
    size = 0;
    rows = 0;
    stored = 0;
    buf = 0;
    if (info == 0 || n == 0 || data == 0 || types == 0) {
        slot_free(id);
        return 8;
    }
    *data = 0;
    *types = 0;
    kind = info->kind;
    if (kind != 10 && kind != 11)
        err = 8;
    if (err == 0)
        err = slot_check(id, 1);
    if (err == 0) {
        rows = g_slots[id]->dim[0];
        if (rows == 0)
            err = 8;
        else
            for (i = 1; i < 3; i++)
                if (g_slots[id]->dim[i] != 0) {
                    err = 8;
                    i = 3;
                }
    }
    if (err == 0)
        err = slot_types(id, kind, &count, &stored, &size);
    if (err == 0) {
        buf = internStarRec_PAL_malloc(size * rows);
        if (buf == 0)
            err = 6;
    }
    if (buf != 0) {
        char *p = buf;

        for (i = 0; i < rows && err == 0; i++) {
            err = read_row(id, count, stored, 0, 0, p);
            p += size;
        }
    }
    if (err == 0)
        err = slot_verify(id, buf, kind, kind, size);
    if (err != 0) {
        internStarRec_PAL_free(stored);
        internStarRec_PAL_free(buf);
        stored = 0;
        buf = 0;
        count = 0;
    }
    *types = stored;
    *data = buf;
    *n = count;
    slot_free(id);
    return err;
}
