typedef struct VGISpan {
    int unk00;
} VGISpan;

typedef struct VGIRasterJob VGIRasterJob;

struct VGIRasterJob {
    void *user;
    void (*callback)(int y, void *user, VGISpan *spans, int count);
    char pad08[0x14 - 8];
    int cellCount;
    char pad18[0x20 - 0x18];
    int minX;
    int minY;
    int maxX;
    int maxY;
    char pad30[0x40 - 0x30];
    int *cells;
    VGIRasterJob *next;
    VGISpan *spans;
    int spanCount;
    int order;
    int cell;
};

typedef struct VGIRaster {
    char pad000[8];
    int *cells;
    int unk00c;
    VGIRasterJob *jobs[64];
    char pad110[0x118 - 0x110];
    VGISpan *spans;
    char pad11c[0x128 - 0x11c];
    int cellCount;
    int width;
    int height;
    int count;
    char pad138[0x394 - 0x138];
    int mask[64];
    VGIRasterJob *rows[1];
} VGIRaster;

extern int vgiRasterRow(VGIRaster *r, VGIRasterJob *j, int cell, int y) __asm__("FUN_0003ee78");
extern void vgiWordFill(int *p, int v, unsigned n);

static __inline__ int vgiMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b > a)
        a = b;
    return a;
}

int vgiRasterFlush(VGIRaster *r)
{
    VGIRasterJob *stack[64];
    int first = r->height;
    int last = 0;
    int *cells = r->cells;
    VGIRasterJob *head;
    int y;
    int i;

    for (i = 0; i < r->count; i++) {
        VGIRasterJob *j = r->jobs[i];
        int minY = j->minY;
        int maxY = j->maxY;

        first = vgiMin(first, minY);
        last = vgiMax(last, maxY);
        j->cells = cells;
        j->cell = 0;
        j->order = 0x7fffffff - i;
        j->next = r->rows[minY];
        r->rows[minY] = j;
        cells += j->cellCount;
    }
    head = 0;
    for (y = first; y < last; y++) {
        VGIRasterJob *j = r->rows[y];
        VGIRasterJob *before;

        r->rows[y] = 0;
        while (j != 0) {
            VGIRasterJob *next = j->next;
            VGIRasterJob *prev = 0;
            int done = 0;
            VGIRasterJob *p = head;

            while (p != 0) {
                if (p->order > j->order) {
                    if (prev != 0)
                        prev->next = j;
                    else
                        head = j;
                    j->next = p;
                    done = 1;
                    break;
                }
                prev = p;
                p = p->next;
            }
            if (!done) {
                if (prev != 0)
                    prev->next = j;
                else
                    head = j;
                j->next = 0;
            }
            j = next;
        }
        before = 0;
        for (j = head; j != 0; j = j->next) {
            if (j->maxY == y) {
                if (before != 0)
                    before->next = j->next;
                else
                    head = j->next;
            } else {
                before = j;
            }
        }
        if (head != 0) {
            VGISpan *spans;
            int n;
            int k;

            vgiWordFill(r->mask, 0, (r->width + 31) >> 5);
            spans = r->spans;
            for (j = head, n = 0; j != 0; j = j->next) {
                j->spans = spans;
                j->spanCount = 0;
                j->cell = vgiRasterRow(r, j, j->cell, y);
                if (j->spanCount != 0) {
                    stack[n++] = j;
                    spans = j->spans + j->spanCount;
                }
            }
            for (k = n - 1; k >= 0; k--) {
                VGIRasterJob *top = stack[k];

                top->callback(y, top->user, top->spans, top->spanCount);
            }
        }
    }
    r->cellCount = 0;
    r->count = 0;
    return 0;
}
