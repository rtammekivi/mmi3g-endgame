#include "sse.h"

typedef struct {
    char pad0[0xe];
    unsigned short fe;
    char pad10[0xe4 - 0x10];
    unsigned short fe4;
    unsigned short fe6;
    unsigned short fe8;
    unsigned short fea;
    unsigned short fec;
    char padee[0x10c - 0xee];
} SseConfig;

typedef struct {
    int magic;
    SseConfig cfg;
    char pad110[0x21c - 0x110];
    void **f21c;
    void **f220;
    char pad224[0x22c - 0x224];
    void *f22c;
    char pad230[0x234 - 0x230];
    void **f234;
    char pad238[0x23c - 0x238];
    void **f23c;
    char pad240[0x244 - 0x240];
    void *f244;
    char pad248[0x254 - 0x248];
    void *f254;
    char pad258[0x25c - 0x258];
    void *f25c;
    char pad260[0x264 - 0x260];
    void *f264;
    char pad268[0x26c - 0x268];
    void *f26c;
    char pad270[0x274 - 0x270];
    void *f274;
    char pad278[0x27c - 0x278];
    void *f27c;
    char pad280[0x284 - 0x280];
    void *f284;
    char pad288[0x28c - 0x288];
    void *f28c;
    char pad290[0x298 - 0x290];
    void *f298;
    void **f29c;
    char pad2a0[0x2b4 - 0x2a0];
    void *f2b4;
    char pad2b8[0x2bc - 0x2b8];
    void *f2bc;
} SseHandle;

int field_ptr_100(void *o, void **out);
int field_ptr_18(void *o, void **out);
int field_ptr_190(void *o, void **out);
int field_ptr_218(void *o, void **out);
int field_ptr_21c(void *o, void **out);
int field_ptr_28(void *o, void **out);
int field_ptr_2c(void *o, void **out);
int field_ptr_50(void *o, void **out);
int field_ptr_64(void *o, void **out);
int field_ptr_84(void *o, void **out);
int field_ptr_8c(void *o, void **out);
int field_ptr_9c(void *o, void **out);
int get_field_ptr(void *o, void **out, unsigned short type);
int get_field_ptr2(void *o, void **out, unsigned short type);

int field_ptr(SseHandle *h, unsigned short id, void **out)
{
    const unsigned int sub = id & 63;
    const unsigned short idx = (id & 0x3c0) >> 6;
    int ret = 0;
    const SseConfig *c = &h->cfg;
    const int group = id & 0xfc00;

    *out = 0;
    if (sub > 31)
        ret = 0x200;
    else
    switch (group) {
    case 0x400:
        *out = &h->f2bc;
        break;
    case 0x800:
        ret = 0x10c;
        if (idx < c->fe)
            ret = field_ptr_50(h->f21c[idx], out);
        break;
    case 0xc00:
        ret = 0x10c;
        if (idx < c->fe4)
            ret = field_ptr_50(h->f220[idx], out);
        break;
    case 0x3000:
    case 0x4000:
        ret = 0x102;
        if (h->f284 != 0)
            ret = get_field_ptr2(h->f284, out, group);
        break;
    case 0x2c00:
        ret = 0x102;
        if (h->f27c != 0)
            ret = field_ptr_84(h->f27c, out);
        break;
    case 0x2400:
        ret = 0x102;
        if (h->f26c != 0)
            ret = field_ptr_8c(h->f26c, out);
        break;
    case 0x1c00:
        ret = 0x102;
        if (h->f25c != 0)
            ret = field_ptr_100(h->f25c, out);
        break;
    case 0x2800:
        ret = 0x102;
        if (h->f274 != 0)
            ret = field_ptr_8c(h->f274, out);
        break;
    case 0x2000:
        ret = 0x102;
        if (h->f264 != 0)
            ret = field_ptr_100(h->f264, out);
        break;
    case 0x4c00:
        ret = 0x102;
        if (h->f254 != 0)
            ret = field_ptr_28(h->f254, out);
        break;
    case 0x1800:
        ret = 0x102;
        if (h->f28c != 0)
            ret = field_ptr_218(h->f28c, out);
        break;
    case 0x1000:
    case 0x4800:
        ret = get_field_ptr(h->f22c, out, group);
        break;
    case 0x4400:
        ret = 0x10c;
        if (idx < c->fec)
            ret = field_ptr_18(h->f23c[idx], out);
        break;
    case 0x5800:
        ret = 0x10c;
        if (idx < c->fec)
            ret = field_ptr_9c(h->f234[idx], out);
        break;
    case 0x5c00:
        ret = field_ptr_190(h->f244, out);
        break;
    case 0x3c00:
        ret = 0x102;
        if (h->f298 != 0)
            ret = field_ptr_21c(h->f298, out);
        break;
    case 0x1400:
        ret = 0x102;
        if (h->f29c != 0) {
            ret = 0x10c;
            if (idx < c->fe8)
                ret = field_ptr_2c(h->f29c[idx], out);
        }
        break;
    case 0x6000:
        ret = 0x102;
        if (h->f2b4 != 0)
            ret = field_ptr_64(h->f2b4, out);
        break;
    default:
        ret = 0x201;
        break;
    }
    return ret;
}
