#include <string.h>

typedef struct HGJMemFrame {
    int idx;
    int counter;
} HGJMemFrame;

typedef struct HGJMemory {
    void *heap;
    char *tempBase;
    char *tempTop;
    int tempFree;
    int *fail;
    int failCount;
    HGJMemFrame state;
} HGJMemory;

extern void *hgHeapCreate(void *(*alloc)(int), void *ctx, void (*free)(void *)) __asm__("FUN_00041bd8");
extern void hgHeapDestroy(void *h) __asm__("FUN_00041c40");
extern void *hgHeapAlloc(void *h, int size) __asm__("FUN_00041268");
extern void hgHeapFree(void *h, void *p) __asm__("FUN_00041778");
extern void *hgHeapRealloc(void *h, void *p, int size) __asm__("FUN_00041ab0");
extern void *hgSysMalloc(int size);
extern void hgSysFree(void *p);

static const unsigned hgMemTempHeader;

void *hgMemAlloc(HGJMemory *m, int size, const char *tag, const char *file, int line);
void hgMemFree(HGJMemory *m, void *p);
int hgMemSetFailPattern(HGJMemory *m, const int *v, int n);

HGJMemory *hgMemCreate(int size)
{
    HGJMemory tmp;
    HGJMemory *m;

    tmp.fail = 0;
    tmp.failCount = 0;
    tmp.state.idx = 0;
    tmp.state.counter = 0;
    tmp.heap = hgHeapCreate(hgSysMalloc, 0, hgSysFree);
    if (tmp.heap == 0)
        return 0;
    m = hgMemAlloc(&tmp, size + sizeof(HGJMemory), "HGJMemory", "../../../../libs/hgjava/src/c/core/hgjMemory.c",
                   104);
    if (m == 0) {
        hgHeapDestroy(tmp.heap);
        return 0;
    }
    *m = tmp;
    m->tempBase = (char *)(m + 1);
    m->tempTop = (char *)(m + 1);
    m->tempFree = size;
    return m;
}

void hgMemDestroy(HGJMemory *m)
{
    HGJMemory tmp;

    hgMemSetFailPattern(m, 0, 0);
    tmp = *m;
    hgMemFree(&tmp, m);
    hgHeapDestroy(tmp.heap);
}

int hgMemShouldFail(HGJMemory *m)
{
    if (m->failCount == 0)
        return 0;
    if (m->state.counter < m->fail[m->state.idx]) {
        m->state.counter++;
        return 0;
    }
    m->state.counter = 0;
    if (++m->state.idx == m->failCount)
        m->state.idx = 0;
    return 1;
}

void *hgMemAlloc(HGJMemory *m, int size, const char *tag, const char *file, int line)
{
    if (hgMemShouldFail(m))
        return 0;
    return hgHeapAlloc(m->heap, size);
}

void hgMemFree(HGJMemory *m, void *p)
{
    if (p != 0)
        hgHeapFree(m->heap, p);
}

void *hgMemRealloc(HGJMemory *m, void *p, int size)
{
    if ((p == 0 || size != 0) && hgMemShouldFail(m))
        return 0;
    return hgHeapRealloc(m->heap, p, size);
}

void *hgMemTempAlloc(HGJMemory *m, int size)
{
    unsigned n = (size + hgMemTempHeader + 3) >> 2;
    int bytes = n * 4;
    int *p;

    if (m->tempFree >= bytes) {
        p = (int *)m->tempTop + 2;
        p[-2] = n;
        p[-1] = (int)m;
        m->tempTop += bytes;
        m->tempFree -= bytes;
        return p;
    }
    p = hgMemAlloc(m, size + 4, "HGJMemory TempData", "../../../../libs/hgjava/src/c/core/hgjMemory.c", 301);
    if (p == 0)
        return 0;
    *p = 0;
    return p + 1;
}

void hgMemTempFree(HGJMemory *m, void *q)
{
    int *p = q;
    int n;

    if (p == 0)
        return;
    if (p[-1] == 0) {
        hgMemFree(m, p - 1);
        return;
    }
    n = p[-2] * 4;
    m->tempTop -= n;
    m->tempFree += n;
}

int hgMemSetFailPattern(HGJMemory *m, const int *v, int n)
{
    int *p = 0;

    if (n != 0) {
        p = hgMemAlloc(m, n * 4, "HGJMemory.failPattern", "../../../../libs/hgjava/src/c/core/hgjMemory.c", 388);
        if (p == 0)
            return 0;
        memcpy(m->fail, v, n * 4);
    }
    hgMemFree(m, m->fail);
    m->fail = p;
    m->failCount = n;
    m->state.idx = 0;
    m->state.counter = 0;
    return 1;
}

void hgMemPush(HGJMemory *m, HGJMemFrame *f)
{
    *f = m->state;
}

void hgMemPop(HGJMemory *m, HGJMemFrame *f)
{
    if (m->fail != 0)
        m->state = *f;
}

static const unsigned hgMemTempHeader = 8;
