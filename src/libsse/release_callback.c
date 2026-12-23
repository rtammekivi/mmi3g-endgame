#include "sse.h"

typedef struct {
    int magic;
    char p[0x130];
    char msg[200];
    char p1[0x218 - 0x1fc];
    void *mem;
} H;

extern const char g_empty[] __attribute__((visibility("hidden")));
extern int field_ptr(H *, unsigned short, void ****) __asm__("FUN_00003dfc");
extern void pool_free(void *, void *);

int release_callback(H *h, unsigned short id)
{
    int ret = 0;
    void ***s = 0;

    if (h == 0)
        ret = 0x101;
    else if (h->magic != 0xe6702f)
        ret = 0x105;
    else {
        StarRec_PAL_strncpy(h->msg, g_empty, 200);
        ret = field_ptr(h, id, &s);
    }
    if (ret == 0 && s != 0 && *s != 0) {
        int i;

        pool_free(h->mem, (*s)[id & 63]);
        (*s)[id & 63] = 0;
        for (i = 31; i >= 0; i--)
            if ((*s)[i] != 0)
                break;
        if (i < 0) {
            pool_free(h->mem, *s);
            *s = 0;
        }
    }
    return ret;
}
