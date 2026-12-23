typedef struct HGHeap {
    int unk00[90];
} HGHeap;

typedef struct HGProgramTable {
    int count;
    int *programs[1];
} HGProgramTable;

typedef struct HGProgramCache {
    int unk000[212];
    void *queue;
    int unk354[6];
    HGHeap heap;
    HGProgramTable *table;
} HGProgramCache;

typedef struct HGHeapEntry {
    char *data;
    int moved;
} HGHeapEntry;

extern char *hgHeapFind(HGHeap *h, const int *key, int n);
extern HGHeapEntry hgHeapAdd(HGHeap *h, const unsigned *data, int size, const int *key, int n) __asm__("FUN_00040fac");
extern long long hgFontRunLocal(unsigned *out, int size, int *program, const int *key, int e, int f, int g, int h);
extern void vgiQueueClearRefs(void *q);
extern const char hgByteOrder[] __asm__("d_0004a680") __attribute__((visibility("hidden")));

static __inline__ unsigned hgSwap(unsigned w)
{
    return w >> 24 | (w >> 16 & 0xff) << 8 | (w >> 8 & 0xff) << 16 | w << 24;
}

char *hgProgramRun(HGProgramCache *c, int id, const int *key, int n, int limit, unsigned *buf, int size)
{
    HGHeap *h = &c->heap;
    char *found;
    int *program;
    HGHeapEntry e;
    long long used;
    int bytes;

    found = hgHeapFind(h, key, n);
    if (found != 0)
        return found;
    program = c->table->programs[id];
    if (program == 0)
        return 0;
    used = hgFontRunLocal(buf, size, program, key, limit, 0, 0, 0);
    if (hgByteOrder[0] == 0x12) {
        unsigned *p = buf;
        unsigned *end = (unsigned *)((char *)buf + ((int)used & ~3));

        while (p != end) {
            *p = hgSwap(*p);
            p++;
        }
    }
    bytes = ((int)used + 3) & ~3;
    e = hgHeapAdd(h, buf, bytes, key, n);
    if (e.moved)
        vgiQueueClearRefs(c->queue);
    return e.data;
}
