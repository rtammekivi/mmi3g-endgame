#include "slots.h"

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
int read_nr4(int id, void *p, int n);
int read_ni2(int id, void *p, int n);
int mask_range(int type);

int read_row(int id, int n, const int *types, const int *offsets, char *out, char *row)
{
    int err = 0;
    int offset = -1;
    int pos = 0;
    int i;

    for (i = 0; i < n && err == 0; i++) {
        char *p;
        int type;
        int count;

        if (offsets != 0)
            offset = offsets[i];
        p = row + pos;
        type = types[i];
        count = 1;
        if (mask_range(type)) {
            i++;
            count = -types[i];
        }
        switch (type) {
        case 2:
        case 12:
            if (read_nr4(id, p, count) != count)
                err = 1;
            else if (offset != -1)
                StarRec_PAL_memcpy(out + offset, p, count * 4);
            break;
        case 3:
        case 4:
        case 13:
        case 14:
            if (read_ni4(id, p, count) != count)
                err = 1;
            else if (offset != -1)
                StarRec_PAL_memcpy(out + offset, p, count * 4);
            break;
        case 5:
        case 6:
        case 15:
        case 16:
            if (read_ni2(id, p, count) != count)
                err = 1;
            else if (offset != -1)
                StarRec_PAL_memcpy(out + offset, p, count * 2);
            break;
        case 7:
        case 8:
        case 9:
        case 17:
        case 18:
            if (read_ni1(id, p, count) != count)
                err = 1;
            else if (offset != -1)
                StarRec_PAL_memcpy(out + offset, p, count);
            break;
        default:
            err = 1;
            break;
        }
        pos += mask_b(type) * count;
    }
    return err;
}
