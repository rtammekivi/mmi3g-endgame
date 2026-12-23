#include "slots.h"

void slot_free(int id);

int slot_verify(int id, const void *data, int kind, int alt, int size)
{
    int magic;
    int check;
    const unsigned char *p;
    const unsigned char *const *rows;
    int sum;
    int count;
    int total;
    int width;
    int i;
    const SlotHeader *h;
    int type;

    if (read_i4(id, &magic) != 1)
        return 1;
    if ((magic & 0xffffff00) != 0x0a0d0a00)
        return 7;
    if (magic != (magic & 0xffffff00))
        return 4;
    if (read_i4(id, &check) != 1)
        return 1;
    rows = data;
    p = data;
    sum = 0;
    count = 0;
    for (i = 0; i < 3; i++)
        if (g_slots[id]->dim[i] != 0)
            count++;
    if (data != 0) {
        h = g_slots[id];
        type = h->kind;
        if (kind != type && alt != type) {
            slot_free(id);
            return 8;
        }
        total = 0;
        for (i = 0; i < 3; i++)
            total += h->dim[i];
        width = type == 11 ? size : mask_b(type);
        if (width == 0) {
            slot_free(id);
            return 8;
        }
        if (total != (unsigned int)g_slots[id]->bytes / width) {
            slot_free(id);
            return 7;
        }
        if (count == 1) {
            const int bytes = g_slots[id]->bytes;
            const unsigned int *w = (const unsigned int *)p;
            const unsigned char *b;

            for (i = bytes >> 2; i > 0; i--) {
                const unsigned int v = *w++;

                sum += v & 0xff;
                sum += (v & 0xff00) >> 8;
                sum += (v & 0xff0000) >> 16;
                sum += (v & 0xff000000) >> 24;
            }
            for (i = 0, b = p + bytes - 1; i < bytes % 4; i++, b--)
                sum += *b;
        } else if (count == 2) {
            const int n = g_slots[id]->dim[0];
            const int m = mask_b(g_slots[id]->kind);
            int j;
            int len;

            if (m == 0) {
                slot_free(id);
                return 8;
            }
            len = g_slots[id]->dim[1] * m;
            for (i = 0; i < n; i++)
                for (j = 0; j < len; j++)
                    sum += rows[i][j];
        } else
            return 4;
        if (sum != check)
            return 3;
    }
    return 0;
}
