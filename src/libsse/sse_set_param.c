#include "sse.h"

typedef struct {
    int magic;
    char pad4[0x130];
    char msg[200];
} SseHandle;

typedef __builtin_va_list va_list;

extern const char g_empty[] __attribute__((visibility("hidden")));
extern const char g_unknown_id[] __asm__("d_0003469c") __attribute__((visibility("hidden")));
int sseSetData(SSE *h, int id, void *buf, int size, void *e);

int sseSetParam(SSE *h, unsigned int id, ...)
{
    int ret = 0x101;
    va_list ap;

    if (h != 0) {
        ret = 0x105;
        if (((SseHandle *)h)->magic == 0xe6702f) {
            int flag;
            int value;
            StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_empty, 200);
            __builtin_va_start(ap, id);
            switch (id) {
            case 12:
                flag = __builtin_va_arg(ap, int);
                ret = sseSetData(h, 8, 0, 4, &flag);
                break;
            case 27:
                value = __builtin_va_arg(ap, int);
                ret = sseSetData(h, 28, 0, 4, &value);
                break;
            case 28:
                value = __builtin_va_arg(ap, int);
                ret = sseSetData(h, 29, 0, 4, &value);
                break;
            case 6:
                value = __builtin_va_arg(ap, int);
                ret = sseSetData(h, 9, 0, 4, &value);
                break;
            case 8:
                value = __builtin_va_arg(ap, int);
                ret = sseSetData(h, 12, 0, 4, &value);
                break;
            case 7:
                value = __builtin_va_arg(ap, int);
                ret = sseSetData(h, 10, 0, 4, &value);
                break;
            case 11:
            case 24:
                value = __builtin_va_arg(ap, int);
                ret = sseSetData(h, 23, 0, 4, &value);
                break;
            case 25:
                value = __builtin_va_arg(ap, int);
                ret = sseSetData(h, 24, 0, 4, &value);
                break;
            case 26:
                value = __builtin_va_arg(ap, int);
                ret = sseSetData(h, 25, 0, 4, &value);
                break;
            case 36:
                ret = 0x10b;
                StarRec_PAL_strncpy(((SseHandle *)h)->msg, "obsolete parameter ID", 200);
                break;
            default:
                ret = 0x10b;
                StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_unknown_id, 200);
                break;
            }
        }
    }
    return ret;
}
