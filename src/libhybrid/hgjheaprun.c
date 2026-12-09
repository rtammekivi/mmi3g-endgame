typedef struct HGHeapRun {
    struct HGHeapRun *prev;
    struct HGHeapRun *next;
    int unk08;
    int addr;
    int len;
} HGHeapRun;

typedef struct HGHeap {
    int unk00[3];
    HGHeapRun *active;
} HGHeap;

HGHeapRun *hgHeapFindRun(HGHeap *h, int size)
{
    HGHeapRun *r = h->active;

    while (r != 0) {
        if (r->len >= size)
            return r;
        r = r->next;
    }
    return 0;
}
