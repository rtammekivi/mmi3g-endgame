#include "slots.h"

int types_size(int n, int *types, int *total);

int slot_types(int id, int kind, int *count, int **types, int *size)
{
    int err = 0;
    int n = 0;
    int total;

    *types = 0;
    *size = 0;
    *count = 0;
    if (read_ni4(id, &n, 1) != 1)
        err = 1;
    if (err == 0) {
        int *buf;

        *count = n;
        buf = internStarRec_PAL_malloc(n * 4);
        if (buf == 0)
            err = 6;
        else {
            *types = buf;
            if (kind == 11) {
                unsigned char *tmp = internStarRec_PAL_malloc(n + 1);

                if (tmp == 0)
                    err = 6;
                else {
                    if (read_ni1(id, tmp, n + 1) != n + 1)
                        err = 1;
                    else {
                        unsigned char sum = n + ((unsigned int)n >> 8) + ((unsigned int)n >> 16) + ((unsigned int)n >> 24);

                        int i;

                        for (i = 0; i < n; i++) {
                            buf[i] = tmp[i];
                            sum += tmp[i];
                        }
                        if (tmp[n] != sum)
                            err = 3;
                    }
                    internStarRec_PAL_free(tmp);
                }
            } else if (read_ni4(id, buf, n) != n)
                err = 1;
        }
    }
    if (err == 0) {
        total = 0;
        err = types_size(n, *types, &total);
        if (err == 0 && kind == 11) {
            int bytes = total;
            int i;

            for (i = 0; i < 3; i++) {
                if (g_slots[id]->dim[i] != 0)
                    bytes *= g_slots[id]->dim[i];
                else
                    i = 3;
            }
            if (bytes != g_slots[id]->bytes)
                err = 7;
        }
    }
    if (err == 0)
        *size = total;
    else {
        internStarRec_PAL_free(*types);
        *types = 0;
    }
    return err;
}
