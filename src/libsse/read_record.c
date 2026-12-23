#include "slots.h"

int mask_range(int type) __attribute__((const));
void slot_free(int id);
int slot_types(int id, int kind, int *count, int **types, int *size);
int slot_verify(int id, const void *data, int kind, int alt, int size);
int read_row(int id, int n, const int *types, const int *offsets, char *out, char *row);

int read_record(int id, int n, const int *types, const int *offsets, void *out)
{
    int err = 0;
    int size = 0;
    int count = 0;
    int *stored = 0;
    int kind;
    void *buf = 0;
    void *dst = out;
    const SlotHeader *h;
    int i;
    const SlotHeader *g;

    if (out == 0 || offsets == 0 || types == 0) {
        slot_free(id);
        return 8;
    }
    h = g_slots[id];
    kind = h->kind;
    if (kind != 10 && kind != 11)
        err = 4;
    if (err != 0)
        goto done;
    err = slot_check(id, 1);
    if (err == 0) {
        if (h->dim[0] != 1)
            err = 8;
        else
            for (i = 1, g = h; i < 3; i++)
                if (g->dim[i] != 0) {
                    err = 8;
                    i = 3;
                }
    }
    if (err == 0)
        err = slot_types(id, kind, &count, &stored, &size);
    if (err == 0) {
        if (n != count)
            err = 1;
        for (i = 0; i < count && err == 0; i++) {
            if (types[i] != stored[i])
                err = 1;
            else if (mask_range(types[i])) {
                i++;
                if (i == count || -types[i] < -stored[i])
                    err = 1;
            }
        }
    }
    if (err == 0) {
        buf = internStarRec_PAL_malloc(size);
        if (buf == 0)
            err = 6;
    }
    if (err == 0)
        err = read_row(id, count, stored, offsets, dst, buf);
    if (err == 0)
        err = slot_verify(id, buf, kind, kind, size);
done:
    internStarRec_PAL_free(stored);
    internStarRec_PAL_free(buf);
    slot_free(id);
    return err;
}
