#include "sse.h"

typedef struct {
    char pad0[12];
    short fc;
    unsigned short fe;
    char pad10[4];
    short f14;
    short f16;
    short f18;
    char pad1a[6];
    int f20;
    char pad24[24];
    int f3c;
    int f40;
    int f44;
    int f48;
    int f4c;
    int f50;
    int f54;
    int f58;
    int f5c;
    char pad60[4];
    int f64;
    int f68;
    int f6c;
    int f70;
    char pad74[4];
    int f78;
    char pad7c[8];
    int f84;
    int f88;
    char pad8c[4];
    int f90;
    int f94;
    int f98;
    char pad9c[68];
    short fe0;
    char pade2[2];
    unsigned short fe4;
    unsigned short fe6;
    unsigned short fe8;
    char padea[4];
    unsigned short fee;
    unsigned short ff0;
} SseConfig;

typedef struct {
    int magic;
    SseConfig cfg;
    char padf6[0x134 - 0xf8];
    char msg[200];
} SseHandle;

typedef __builtin_va_list va_list;

extern const char g_empty[] __attribute__((visibility("hidden")));
extern const char g_bad_id[] __attribute__((visibility("hidden")));

int sseGetParam(SSE *h, unsigned int id, ...)
{
    SseHandle *p = (SseHandle *)h;
    SseConfig *cfg;
    int ret = 0;
    va_list ap;

    if (p == 0)
        ret = 0x101;
    else if (p->magic != 0xe6702f)
        ret = 0x105;
    else {
        cfg = &p->cfg;
        StarRec_PAL_strncpy(p->msg, g_empty, 200);
        __builtin_va_start(ap, id);
        switch (id) {
        case 0:
            *__builtin_va_arg(ap, int *) = cfg->fe;
            break;
        case 1:
        case 4:
            *__builtin_va_arg(ap, int *) = cfg->fe8;
            break;
        case 2:
            *__builtin_va_arg(ap, int *) = cfg->fe4;
            break;
        case 3:
            *__builtin_va_arg(ap, int *) = cfg->fe6;
            break;
        case 5:
            *__builtin_va_arg(ap, int *) = cfg->f44;
            break;
        case 6:
            *__builtin_va_arg(ap, int *) = cfg->f3c;
            break;
        case 7:
            *__builtin_va_arg(ap, int *) = cfg->f40;
            break;
        case 8:
            *__builtin_va_arg(ap, int *) = cfg->f48;
            break;
        case 9:
            *__builtin_va_arg(ap, int *) = cfg->f4c;
            break;
        case 12:
            *__builtin_va_arg(ap, int *) = cfg->f20;
            break;
        case 14:
            *__builtin_va_arg(ap, int *) = cfg->f50;
            break;
        case 15:
            *__builtin_va_arg(ap, int *) = cfg->f54;
            break;
        case 16:
            *__builtin_va_arg(ap, int *) = cfg->f64;
            break;
        case 17:
            *__builtin_va_arg(ap, int *) = cfg->f68;
            break;
        case 18:
            *__builtin_va_arg(ap, int *) = cfg->f78;
            break;
        case 19:
            *__builtin_va_arg(ap, short *) = cfg->f16;
            break;
        case 20:
            *__builtin_va_arg(ap, short *) = cfg->f14;
            break;
        case 21:
            *__builtin_va_arg(ap, short *) = cfg->fe0;
            break;
        case 22:
            *__builtin_va_arg(ap, int *) = cfg->fee;
            break;
        case 23:
            *__builtin_va_arg(ap, int *) = cfg->ff0;
            break;
        case 11:
        case 24:
            *__builtin_va_arg(ap, int *) = cfg->f84;
            break;
        case 25:
            *__builtin_va_arg(ap, int *) = cfg->f88;
            break;
        case 26:
            *__builtin_va_arg(ap, int *) = cfg->f90;
            break;
        case 27:
            *__builtin_va_arg(ap, int *) = cfg->f94;
            break;
        case 28:
            *__builtin_va_arg(ap, int *) = cfg->f98;
            break;
        case 29:
            *__builtin_va_arg(ap, short *) = 0;
            break;
        case 30:
            *__builtin_va_arg(ap, short *) = cfg->f18;
            break;
        case 31:
            *__builtin_va_arg(ap, short *) = cfg->fc;
            break;
        case 32:
            *__builtin_va_arg(ap, int *) = cfg->f58;
            break;
        case 33:
            *__builtin_va_arg(ap, int *) = cfg->f5c;
            break;
        case 34:
            *__builtin_va_arg(ap, int *) = cfg->f6c;
            break;
        case 35:
            *__builtin_va_arg(ap, int *) = cfg->f70;
            break;
        case 36:
        case 37:
            *__builtin_va_arg(ap, int *) = 1;
            break;
        default:
            StarRec_PAL_strncpy(p->msg, g_bad_id, 200);
            ret = 0x10b;
            break;
        }
    }
    return ret;
}
