/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btch.h"
#include "dlist.h"

struct sppch_cfg {
    void (*cb)(void *ev);
    unsigned short psm;
};

struct sppch_buf {
    struct dl dl;
    unsigned char *data;
    char padc[0x3c - 0xc];
};

struct sppch_chan {
    int inuse;
    unsigned char state;
    unsigned char f5;
    char pad6[0x1c - 6];
    struct bt_ch rf;
    char padrf[0x84 - sizeof(struct bt_ch)];
    struct bt_ch rf2;
    char padrf2[0x84 - sizeof(struct bt_ch)];
    char pad124[0x129 - 0x124];
    unsigned char f129;
    char pad12a[0x138 - 0x12a];
    unsigned char f138;
    char pad139[3];
    void *f13c;
    unsigned short f140;
    char pad142[2];
    void (*f144)(void *);
    char pad148[0x156 - 0x148];
    unsigned short f156;
    char pad158[0x1a0 - 0x158];
    int f1a0;
    char pad1a4[4];
    struct bt_chReq req;
    char pad1c0[0x240 - 0x1c0];
    void (*cb)(void *ev);
    char pad244[0x288 - 0x244];
};

struct sppch_rec {
    struct dl dl;
    unsigned char nattr;
    void *attrs;
    int f10;
};

struct sppch_attr {
    unsigned short id;
    unsigned short f2;
    void *val;
    int f8;
};

struct sppch {
    int f0;
    unsigned char f4;
    unsigned char cls[14];
    unsigned char proto[3];
    char pad16[2];
    struct sppch_attr attrs[7];
    struct sppch_rec rec;
    char pad80[0x90 - 0x80];
    unsigned char name[0x1b];
    char fab;
    struct dl pool;
    struct sppch_buf buf[5];
    unsigned char data[5][50];
    char pad2da[0x46a - 0x2da];
    unsigned short f46a;
    unsigned short f46c;
    char pad46e[2];
    struct sppch_chan ch[2];
};

extern struct sppch sppch __asm__("d_083d54bc");
extern const unsigned char sppch_cls[] __asm__("d_08386ddc");
extern const unsigned char sppch_proto[] __asm__("d_08386dd8");
extern const unsigned char sppch_attrInit[] __asm__("d_08386d48");
extern const unsigned char sppch_name[] __asm__("d_08386d2c");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int bt_chOpen(struct bt_ch *c, void *arg, unsigned char n) __asm__("FUN_081f389c");
int sppch_sdpAdd(void *r) __asm__("FUN_081fa20c");
void sppch_rfEvent(void *c) __asm__("FUN_081e92ac");
void sppch_chEvent(void *ev) __asm__("FUN_081e8d88");

int sppch_init(struct sppch_cfg *cfg) __asm__("FUN_081e81ac");

static __inline__ void dl_init(struct dl *l)
{
    l->next = l->prev = l;
}

int sppch_init(struct sppch_cfg *cfg)
{
    int ret;
    unsigned char i;
    void **q;

    if (cfg == 0)
        return 18;
    if (sppch.f0 == 1) {
        ret = 11;
        goto out;
    }
    sppch.f0 = 0;
    sppch.fab = 0;
    dl_init(&sppch.pool);
    for (i = 0; i < 5; i++) {
        sppch.buf[i].data = sppch.data[i];
        dl_insertTail(&sppch.pool, &sppch.buf[i].dl);
    }
    sppch.f46a = 0;
    for (i = 0; i < 2; i++) {
        sppch.ch[i].cb = cfg->cb;
        sppch.ch[i].inuse = 0;
        sppch.ch[i].state = 0;
        q = sppch.ch[i].req.dl;
        q[0] = 0;
        q[1] = 0;
        sppch.ch[i].req.cb = sppch_chEvent;
        sppch.ch[i].f129 = 0;
        sppch.ch[i].rf.mtu = 0x29b;
        sppch.ch[i].rf.f8 = sppch_rfEvent;
        sppch.ch[i].rf.f0e = 0;
        sppch.ch[i].rf2.mtu = 0x29b;
        sppch.ch[i].rf2.f8 = sppch_rfEvent;
        sppch.ch[i].rf2.f0e = 0;
        ret = bt_chOpen(&sppch.ch[i].rf, &sppch.fab, 1);
        if (ret != 0)
            goto fail;
        sppch.ch[i].f5 = 0x11;
        sppch.ch[i].f1a0 = 0;
        sppch.ch[i].f13c = sppch.name;
        sppch.ch[i].f140 = 0x1b;
        sppch.ch[i].f138 = 6;
        sppch.ch[i].f144 = sppch_chEvent;
        sppch.ch[i].f156 = 4;
    }
    bt_memcpy(sppch.cls, sppch_cls, 14);
    sppch.cls[13] = sppch.fab;
    bt_memcpy(sppch.proto, sppch_proto, 3);
    be16_put(sppch.proto + 1, cfg->psm);
    bt_memcpy(sppch.attrs, sppch_attrInit, 84);
    sppch.attrs[1].val = sppch.cls;
    sppch.attrs[6].val = sppch.proto;
    sppch.rec.nattr = 7;
    sppch.rec.attrs = sppch.attrs;
    sppch.rec.f10 = 0x200408;
    ret = sppch_sdpAdd(&sppch.rec);
    if (ret != 0) {
fail:
        ret = 1;
    } else {
        bt_memcpy(sppch.name, sppch_name, 0x1b);
        sppch.f46c = 0xe0;
        sppch.f0 = 1;
    }
out:
    return ret;
}
