#include "sse.h"

typedef struct {
    int magic;
    char pad4[0x130];
    char msg[200];
} DataHandle;

typedef struct {
    char pad[32];
    int type;
    char pad2[8];
} ParamEntry;

extern unsigned int StarRec_PAL_strlen(const char *s);
extern const char g_empty[] __attribute__((visibility("hidden")));
extern int g_pcount __asm__("d_0003b29c");
extern ParamEntry g_params[] __asm__("d_0003b2a0");
extern int param_get(SSE *h, int i, void *buf, int *size, int e) __asm__("FUN_00005180");
extern void set_error(SSE *h, int code) __asm__("FUN_00001a14");

int sseGetData(SSE *h, int id, void *buf, int *size, int e)
{
    int ret = 0x10b;

    if (h == 0 || size == 0)
        ret = 0x101;
    else if (((DataHandle *)h)->magic != 0xe6702f && ((DataHandle *)h)->magic != 0xa96709)
        ret = 0x105;
    else {
        int i;
        StarRec_PAL_strncpy(((DataHandle *)h)->msg, g_empty, 200);
        for (i = 0; i < g_pcount; i++) {
            if (g_params[i].type == id) {
                ret = param_get(h, i, buf, size, e);
                i = g_pcount;
            }
        }
        if (StarRec_PAL_strlen(((DataHandle *)h)->msg) == 0)
            set_error(h, ret);
    }
    return ret;
}
