#include "sse.h"

typedef struct {
    unsigned *frame;
    void *arg;
    unsigned flags;
    int limit;
    char *buf;
    int (*fn)(void *arg, int size, char *buf, void *user);
    void *user;
} Hook;

int cb_stub(void *h, int rows, int cols, unsigned type, void *data, Hook *ctx)
{
    unsigned char kind;
    unsigned char nrows;
    unsigned short ncols;
    int elem = 1;
    int err = 0;
    int size = 0;
    int pos = 0;
    int flat = 0;
    int mode;
    Hook *hook = 0;
    int offset = 0;
    int count = 0;
    int first = 0;
    int last = 0;

    if (data == 0 || ctx == 0)
        err = 1;
    else {
        kind = 0;
        nrows = 0;
        ncols = 0;
        nrows = rows;
        if (nrows == 0) {
            nrows = 1;
            flat = 1;
        }
        ncols = cols;
        kind = type;
        if (flat != 0) {
            if (ncols != cols)
                err = 2;
        } else if (nrows * ncols != rows * cols)
            err = 2;
        if (err == 0) {
            unsigned flags, top;
            int step, row;

            flags = ctx->flags;
            hook = ctx;
            top = flags >> 28;
            mode = top & 15;
            step = (flags >> 24) & 15;
            row = (flags >> 20) & 15;
            offset = (flags >> 12) & 0xff;
            count = (flags >> 4) & 0xff;
            if (top & 4) {
                if ((top & 3) == 3)
                    err = 6;
                else
                    last = 0;
            } else {
                first = 0;
                last = nrows;
                if (row != 0) {
                    first = row - 1;
                    last = 1;
                }
                if (first >= nrows || first + last > nrows)
                    err = 5;
                if (count == 0)
                    count = cols;
                if (offset >= cols || offset + count > cols)
                    err = 4;
            }
            if (err == 0) {
                if (*hook->frame % (step + 1) != 0)
                    err = 20;
                if (err == 0) {
                    pos = 0;
                    if ((mode & 2) == 0) {
                        size = 4;
                        StarRec_PAL_memcpy(hook->buf, hook->frame, size);
                        pos += size;
                    }
                    if ((mode & 1) == 0) {
                        StarRec_PAL_memcpy(hook->buf + pos, &kind, 1);
                        pos++;
                        StarRec_PAL_memcpy(hook->buf + pos, &nrows, 1);
                        pos++;
                        size = 2;
                        StarRec_PAL_memcpy(hook->buf + pos, &ncols, size);
                        pos += size;
                    }
                }
            }
        }
    }
    if (err == 0) {
        switch (type) {
        case 0:
        case 1:
            elem = 1;
            break;
        case 2:
        case 3:
            elem = 2;
            break;
        case 4:
        case 5:
            elem = 4;
            break;
        case 6:
            elem = 4;
            break;
        case 7:
        case 8:
        case 9:
            elem = 8;
            break;
        case 10:
            elem = 16;
            break;
        case 11:
            elem = 2;
            break;
        case 12:
        case 13:
            elem = 4;
            break;
        case 14:
            elem = 8;
            break;
        default:
            err = 2;
            break;
        }
        size = count * elem;
        if (err == 0) {
            if (last * size + pos > hook->limit)
                err = 3;
        }
    }
    if (err == 0 && last != 0) {
        const int skip = elem * offset;

        if (flat != 0) {
            StarRec_PAL_memcpy(hook->buf + pos, (char *)data + skip, size);
            pos += size;
        } else {
            int i;

            for (i = first; i < last; i++) {
                char *row = ((char **)data)[i];

                StarRec_PAL_memcpy(hook->buf + pos, row + skip, size);
                pos += size;
            }
        }
    }
    if (err == 0)
        hook->fn(hook->arg, pos, hook->buf, hook->user);
    else if (err == 20)
        err = 0;
    return err;
}
