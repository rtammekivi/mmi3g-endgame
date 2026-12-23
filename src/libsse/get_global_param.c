#include "sse.h"

typedef struct {
    char name[32];
    int type;
    int elem;
    short count;
    char mode;
    signed char group;
} ParamEntry;

typedef struct {
    short f0;
    short f2;
    int f4;
    int f8;
    short fc;
    unsigned short fe;
    int f10;
    short f14;
    short f16;
    short f18;
    unsigned short f1a;
    short f1c;
    char pad1e[2];
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    int f34;
    char pad38[4];
    int f3c;
    int f40;
    int f44;
    int f48;
    int f4c;
    int f50;
    int f54;
    int f58;
    int f5c;
    int f60;
    int f64;
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
    int f80;
    int f84;
    int f88;
    int f8c;
    int f90;
    int f94;
    int f98;
    int f9c;
    int fa0;
    int fa4;
    int fa8;
    int fac;
    char padb0[4];
    int fb4;
    char padb8[32];
    short fd8;
    short fda;
    char paddc[2];
    short fde;
    short fe0;
    char pade2[2];
    unsigned short fe4;
    short fe6;
    short fe8;
    char padea[4];
    short fee;
    short ff0;
    short ff2;
    unsigned short ff4;
    char padf6[14];
    short f104;
    short f106;
    short f108;
    short f10a;
} SseConfig;

typedef struct {
    unsigned short count;
    char pad2[6];
    const char *name[1];
} BsdInfo;

typedef struct {
    int magic;
    SseConfig cfg;
    void *frames;
    char pad114[8];
    unsigned short channels;
    char pad11e[6];
    int f124;
    int f128;
    int f12c;
    int f130;
    char msg[200];
    struct {
        char name[28];
        SseMem *mem;
    } phone;
    void **f21c;
    void **f220;
    char pad224[8];
    void *f22c;
    char pad230[0x2cc - 0x230];
    BsdInfo *bsd;
} SseHandle;

typedef struct {
    int pad[7];
} SseInfo;

extern const ParamEntry g_params[] __asm__("d_0003b2a0");
extern int table_lookup(int i);
extern char *StarRec_PAL_strcpy(char *dst, const char *src);
extern int sseGetData(SSE *h, int id, int channel, unsigned int *size, void *buf);
extern void *history_frame(SseHandle *h, int k);
extern void fill_info(unsigned short n, void *frame, SseInfo *out);
extern int get_channel_param(void *o, int idx, unsigned int *size, void *buf);
extern int merge_limits(void **h, int idx, int channel, unsigned short n, void *out);
extern int mem_reserved(SseMem *m);
extern int mem_used(SseMem *m);
extern int mem_total(SseMem *m);
extern int mem_getF14(SseMem *m);
extern int mem_isStatic(SseMem *m);

const char g_no_bsd[] __attribute__((visibility("hidden"))) = "BSD module not initialized";

int get_global_param(SseHandle *h, int idx, int channel, unsigned int *size, void *buf)
{
    int ret = 0;
    SseConfig *cfg = &h->cfg;
    void *frame = 0;
    const int type = g_params[idx].type;
    int count;
    const unsigned int have = *size;

    if (h->frames != 0)
        frame = history_frame(h, cfg->f1a);
    count = g_params[idx].count;
    if (type == 1 && h->channels == 1)
        *size = count * sizeof(SseInfo);
    else
        *size = count * table_lookup(g_params[idx].elem);
    if (buf == 0)
        ret = 0x119a;
    else if (*size > have)
        ret = 0x10e;
    else
        switch (type) {
        case 0:
            *(short *)buf = 0;
            ret = sseGetData((SSE *)h, 0x4800, channel, size, buf);
            break;
        case 1:
            if (frame != 0)
                fill_info(h->channels, frame, buf);
            else
                ret = 0x102;
            break;
        case 0x200:
            ret = 0x118;
            break;
        case 3:
            *(short *)buf = cfg->fe;
            break;
        case 4:
        case 7:
            *(short *)buf = cfg->fe8;
            break;
        case 5:
            *(short *)buf = cfg->fe4;
            break;
        case 6:
            *(short *)buf = cfg->fe6;
            break;
        case 8:
            *(int *)buf = cfg->f20;
            break;
        case 9:
            *(int *)buf = cfg->f3c;
            break;
        case 54:
            *(short *)buf = cfg->fde;
            break;
        case 0xc02:
            *(int *)buf = cfg->f4;
            break;
        case 11:
            *(int *)buf = cfg->f44;
            break;
        case 10:
            *(int *)buf = cfg->f40;
            break;
        case 12:
            *(int *)buf = cfg->f48;
            break;
        case 13:
            *(int *)buf = cfg->f4c;
            break;
        case 14:
            *(int *)buf = cfg->f50;
            break;
        case 15:
            *(int *)buf = cfg->f54;
            break;
        case 18:
            *(int *)buf = cfg->f64;
            break;
        case 19:
            *(int *)buf = cfg->f68;
            break;
        case 22:
            *(int *)buf = cfg->f78;
            break;
        case 0x20a:
        case 30:
            *(short *)buf = cfg->f16;
            break;
        case 55:
            *(short *)buf = cfg->fda;
            break;
        case 0x209:
        case 31:
            *(short *)buf = cfg->f14;
            break;
        case 56:
            *(short *)buf = cfg->fd8;
            break;
        case 70:
            *(short *)buf = cfg->f104;
            break;
        case 71:
            *(short *)buf = cfg->f106;
            break;
        case 72:
            *(short *)buf = cfg->f108;
            break;
        case 73:
            *(short *)buf = cfg->f10a;
            break;
        case 68:
            *(short *)buf = cfg->fe0;
            break;
        case 0x204:
            *(short *)buf = cfg->fee;
            break;
        case 0x205:
            *(short *)buf = cfg->ff0;
            break;
        case 0xc03:
            *(int *)buf = cfg->f8;
            break;
        case 23:
            *(int *)buf = cfg->f84;
            break;
        case 24:
            *(int *)buf = cfg->f88;
            break;
        case 25:
            *(int *)buf = cfg->f90;
            break;
        case 28:
            *(int *)buf = cfg->f94;
            break;
        case 29:
            *(int *)buf = cfg->f98;
            break;
        case 67:
            if (get_channel_param(h->f22c, idx, size, buf) != 0)
                *(int *)buf = cfg->f9c;
            break;
        case 0x202:
            *(short *)buf = 0;
            break;
        case 0x203:
            *(short *)buf = cfg->f18;
            break;
        case 66:
            *(short *)buf = cfg->f2;
            break;
        case 0x206:
            *(short *)buf = cfg->fc;
            break;
        case 16:
            *(int *)buf = cfg->f58;
            break;
        case 17:
            *(int *)buf = cfg->f5c;
            break;
        case 20:
            *(int *)buf = cfg->f6c;
            break;
        case 21:
            *(int *)buf = cfg->f70;
            break;
        case 37:
            *(int *)buf = cfg->f24;
            break;
        case 38:
            *(int *)buf = cfg->f28;
            break;
        case 39:
            *(int *)buf = cfg->f2c;
            break;
        case 60:
            *(int *)buf = cfg->f30;
            break;
        case 75:
            *(int *)buf = cfg->f34;
            break;
        case 76:
            *(int *)buf = cfg->f34;
            break;
        case 40:
            *(int *)buf = cfg->f7c;
            break;
        case 41:
            *(int *)buf = cfg->f8c;
            break;
        case 43:
            *(int *)buf = cfg->fa4;
            break;
        case 42:
            *(int *)buf = cfg->fa0;
            break;
        case 45:
            *(int *)buf = cfg->f74;
            break;
        case 44:
            *(int *)buf = cfg->f60;
            break;
        case 46:
            *(short *)buf = h->channels;
            break;
        case 47:
            *(short *)buf = cfg->ff2;
            break;
        case 48:
            *(int *)buf = cfg->f10;
            break;
        case 32:
            ret = merge_limits(h->f21c, idx, channel, cfg->fe, buf);
            break;
        case 33:
            ret = merge_limits(h->f220, idx, channel, cfg->fe4, buf);
            if (ret == 0 && cfg->ff4 != 1)
                *(unsigned int *)buf /= cfg->ff4;
            break;
        case 34:
            ret = 0x118;
            break;
        case 51:
            StarRec_PAL_strcpy(buf, h->phone.name);
            break;
        case 36:
            *(short *)buf = 0;
            if (h->bsd != 0)
                *(short *)buf = h->bsd->count;
            break;
        case 35:
            if (h->bsd != 0) {
                if (channel == -1)
                    channel = 0;
                if (channel >= 0 && channel < h->bsd->count)
                    StarRec_PAL_strcpy(buf, h->bsd->name[channel]);
                else
                    ret = 0x10c;
            } else {
                StarRec_PAL_strncpy(h->msg, g_no_bsd, 200);
                ret = 0x102;
            }
            break;
        case 49:
            *(int *)buf = h->f124;
            break;
        case 50:
            *(int *)buf = h->f128;
            break;
        case 52:
            *(int *)buf = h->f12c;
            break;
        case 53:
            *(int *)buf = h->f130;
            break;
        case 26:
            *(int *)buf = 1;
            break;
        case 27:
            *(int *)buf = 1;
            break;
        case 57:
            *(int *)buf = cfg->fa8;
            break;
        case 58:
            *(int *)buf = cfg->fac;
            break;
        case 74:
            *(int *)buf = cfg->fb4;
            break;
        case 62:
            *(short *)buf = cfg->f1c;
            break;
        case 61:
            *(short *)buf = cfg->f0;
            break;
        case 63:
            *(int *)buf = mem_used(h->phone.mem);
            break;
        case 69:
            *(int *)buf = mem_total(h->phone.mem);
            break;
        case 64:
            if (mem_isStatic(h->phone.mem))
                *(int *)buf = mem_getF14(h->phone.mem);
            else
                *(int *)buf = mem_reserved(h->phone.mem);
            break;
        case 65:
            *(int *)buf = cfg->f20 != 1 && cfg->f20 != 2 ? 2 : 1;
            break;
        case 77:
            *(int *)buf = cfg->f80;
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
