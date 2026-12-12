/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

struct avrc_attr {
    unsigned short id;
    unsigned short len;
    const void *val;
    int f8;
};

struct avrc_rec {
    struct dl dl;
    unsigned char nattr;
    struct avrc_attr *attrs;
    int f10;
};

struct avrc_sdp {
    struct avrc_rec rec;
    unsigned char f14[0x10];
    struct avrc_attr attrs[5];
    unsigned short refs;
    unsigned char f62[2];
};

extern struct avrc_sdp avrc_sdp[2] __asm__("d_083d5ea8");
extern const struct avrc_attr avrc_sdpAttrs[5] __asm__("d_08390c6c");
extern const unsigned char avrc_tgClass[] __asm__("d_08390ca8");
extern const unsigned char avrc_ctClass[] __asm__("d_08390cdc");
extern const unsigned char avrc_protos[] __asm__("d_08390cc8");
extern const unsigned char avrc_browseGroup[] __asm__("d_08390cc0");
static const unsigned char avrc_profileDesc[] = { 0x35, 0x08, 0x35, 0x06, 0x19, 0x11, 0x0e, 0x09, 0x01, 0x04 };
static const unsigned char avrc_features[] = { 0x09, 0x00, 0x03 };

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
unsigned char sppch_sdpAdd(struct avrc_rec *r) __asm__("FUN_081fa20c");
unsigned char sppch_sdpRemove(struct avrc_rec *r) __asm__("FUN_081fa124");

int avrc_sdpAdd(unsigned short *uuid) __asm__("FUN_08222720");
int avrc_sdpRemove(unsigned short *uuid) __asm__("FUN_08222850");

int avrc_sdpAdd(unsigned short *uuid)
{
    struct avrc_sdp *s;
    int ret = 0;

    if (*uuid != 0x110c) {
        if (*uuid != 0x110e)
            return 1;
        if (++avrc_sdp[0].refs != 1)
            return ret;
        bt_memcpy(avrc_sdp[0].attrs, avrc_sdpAttrs, sizeof(avrc_sdpAttrs));
        avrc_sdp[0].attrs[0].val = avrc_ctClass;
        avrc_sdp[0].attrs[0].len = 5;
        avrc_sdp[0].rec.attrs = avrc_sdp[0].attrs;
        avrc_sdp[0].attrs[1].val = avrc_protos;
        avrc_sdp[0].attrs[1].len = 0x12;
        avrc_sdp[0].attrs[2].val = avrc_browseGroup;
        avrc_sdp[0].attrs[2].len = 5;
        avrc_sdp[0].attrs[3].val = avrc_profileDesc;
        avrc_sdp[0].attrs[3].len = 10;
        avrc_sdp[0].attrs[4].val = avrc_features;
        avrc_sdp[0].attrs[4].len = 3;
        avrc_sdp[0].rec.nattr = 5;
        s = &avrc_sdp[0];
    } else {
        if (++avrc_sdp[1].refs != 1)
            return ret;
        bt_memcpy(avrc_sdp[1].attrs, avrc_sdpAttrs, sizeof(avrc_sdpAttrs));
        avrc_sdp[1].attrs[0].val = avrc_tgClass;
        avrc_sdp[1].attrs[0].len = 5;
        avrc_sdp[1].rec.attrs = avrc_sdp[1].attrs;
        avrc_sdp[1].attrs[1].val = avrc_protos;
        avrc_sdp[1].attrs[1].len = 0x12;
        avrc_sdp[1].attrs[2].val = avrc_browseGroup;
        avrc_sdp[1].attrs[2].len = 5;
        avrc_sdp[1].attrs[3].val = avrc_profileDesc;
        avrc_sdp[1].attrs[3].len = 10;
        avrc_sdp[1].attrs[4].val = avrc_features;
        avrc_sdp[1].attrs[4].len = 3;
        avrc_sdp[1].rec.nattr = 5;
        s = &avrc_sdp[1];
        __asm__ ("" : : "r" (avrc_sdp[1].attrs));
    }
    s->rec.f10 = 0;
    ret = sppch_sdpAdd(&s->rec);
    return ret;
}

int avrc_sdpRemove(unsigned short *uuid)
{
    int ret = 0;

    if (*uuid == 0x110e) {
        if (--avrc_sdp[0].refs == 0)
            ret = sppch_sdpRemove(&avrc_sdp[0].rec);
    } else if (*uuid == 0x110c) {
        if (--avrc_sdp[1].refs == 0)
            ret = sppch_sdpRemove(&avrc_sdp[1].rec);
    } else {
        ret = 1;
    }
    return ret;
}
