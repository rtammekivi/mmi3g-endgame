#include "sse.h"
typedef struct {
    unsigned short n;
    int dims[3];
    void *data[3];
} Rows;

typedef struct {
    Rows *rows;
    int f4;
    int f8;
} RowConfig;

typedef struct {
    int dims[4];
    void *data[5];
    int f36;
    int f40;
    void *track;
} RowView;

typedef struct {
    short n;
    int f4;
    char *name[7];
} RowNames;

extern int mem_bytes(SseMem *m, int n, void **out);
extern int track_new(SseMem *m, void **out);
extern int mem_alloc(SseMem *m, int size, int count, void **out);
int row_view_new(SseMem *m, RowConfig *q, RowView **pa, RowNames **pb)
{
    int ret = 0;
    int i, n = 0;
    RowView *a;
    RowNames *b;

    if (pa == 0 || pb == 0 || q == 0)
        ret = 0x101;
    else if (*pa != 0 && *pb != 0)
        ret = 0x104;
    else if ((*pa != 0 && *pb == 0) || (*pa == 0 && *pb != 0))
        ret = 0x101;
    else {
        n = 0;
        *pa = 0;
        *pb = 0;
        if (q->rows == 0)
            ret = 0x305;
        else if (q->rows->n > 3)
            ret = 0x306;
        else {
            n = q->rows->n;
            for (i = 0; i < n; i++)
                if (q->rows->dims[i] == 0 || q->rows->data[i] == 0)
                    ret = 0x305;
        }
        if (ret == 0) {
            ret = mem_bytes(m, 48, (void **)pa);
            a = *pa;
        }
        if (ret == 0) {
            for (i = 0; i < n; i++) {
                a->dims[i] = q->rows->dims[i];
                a->data[i] = q->rows->data[i];
            }
            a->dims[n] = 0;
            a->f40 = q->f4;
            a->f36 = q->f8;
            ret = track_new(m, &a->track);
        }
        if (ret == 0) {
            ret = mem_bytes(m, 36, (void **)pb);
            b = *pb;
        }
        if (ret == 0) {
            b->n = n;
            ret = mem_alloc(m, n * 65, 1, (void **)&b->name[0]);
        }
        if (ret == 0)
            for (i = 1; i < n; i++)
                b->name[i] = b->name[0] + i * 65;
    }
    return ret;
}
