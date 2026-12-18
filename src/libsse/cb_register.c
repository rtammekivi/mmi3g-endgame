#include "sse.h"

typedef struct {
    void *fn;
    void *arg;
    unsigned short id;
} CbEntry;

typedef struct {
    int magic;
    char pad4[0x130];
    char msg[200];
    char pad1fc[0x1c];
    SseMem *mem;
} CbHandle;

extern const char g_empty[] __attribute__((visibility("hidden")));
extern int field_ptr(CbHandle *h, unsigned short id, CbEntry ****out) __asm__("FUN_00003dfc");
extern int mem_ptrs(SseMem *m, int n, void ***out);

int cb_register(CbHandle *h, unsigned short id, void *fn, void *arg)
{
    int ret = 0;
    CbEntry ***s = 0;
    int k = id & 63;

    if (h == 0 || fn == 0)
        ret = 0x101;
    else if (h->magic != 0xe6702f)
        ret = 0x105;
    else {
        StarRec_PAL_strncpy(h->msg, g_empty, 200);
        ret = field_ptr(h, id, &s);
    }
    if (ret == 0 && s != 0) {
        if (*s == 0)
            ret = mem_ptrs(h->mem, 32, (void ***)s);
        if (ret == 0) {
            if ((*s)[k] == 0)
                ret = mem_bytes(h->mem, 12, (void **)&(*s)[k]);
            if (ret == 0) {
                (*s)[k]->fn = fn;
                (*s)[k]->id = id;
                (*s)[k]->arg = arg;
            }
        }
    }
    return ret;
}
