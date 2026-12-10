#include "sse.h"

typedef struct {
    int magic;
    char pad4[0x130];
    char msg[200];
} DataHandle;

typedef struct {
    char pad[32];
    int type;
    char pad2[7];
    char mode;
} ParamEntry;

extern unsigned int StarRec_PAL_strlen(const char *s);
extern int g_pcount __asm__("d_0003b29c");
extern ParamEntry g_params[] __asm__("d_0003b2a0");
extern const char g_empty[] __attribute__((visibility("hidden")));
extern int param_set(SSE *h, int i, void *buf, int size, void *e) __asm__("FUN_00007390");
extern void set_error(SSE *h, int code) __asm__("FUN_00001a14");

int sseSetData(SSE *h, int id, void *buf, int size, void *e)
{
    int ret = 0x10b;

    if (h == 0 || e == 0)
        ret = 0x101;
    else if (((DataHandle *)h)->magic != 0xe6702f && ((DataHandle *)h)->magic != 0xa96709)
        ret = 0x105;
    else {
        int i;
        StarRec_PAL_strncpy(((DataHandle *)h)->msg, g_empty, 200);
        for (i = 0; i < g_pcount; i++) {
            if (g_params[i].type == id) {
                int c = g_params[i].mode;
                ret = 0x108;
                if (c != 0) {
                    if (c == 2 || c == 4) {
                        ret++;
                        if (((DataHandle *)h)->magic != 0xe6702f)
                            goto stop;
                    }
                    if (c == 1) {
                        ret = 0x10a;
                        if (((DataHandle *)h)->magic != 0xa96709)
                            goto stop;
                    }
                    ret = param_set(h, i, buf, size, e);
                }
            stop:
                i = g_pcount;
            }
        }
        if (StarRec_PAL_strlen(((DataHandle *)h)->msg) == 0)
            set_error(h, ret);
    }
    return ret;
}
