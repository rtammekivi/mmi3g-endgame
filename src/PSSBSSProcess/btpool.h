#ifndef BTPOOL_H
#define BTPOOL_H

#include "dlist.h"
#include "bttimer.h"

struct btpool_buf {
    struct dl link;
    void *data;
    unsigned char fc;
    unsigned char fd;
    unsigned char fe;
    unsigned char ff;
    int f10;
};

struct btp_cfg {
    unsigned char f0[0x20];
    void *f20;
};

struct btp_svcEv {
    unsigned char type;
    unsigned char f1[7];
    struct btp_svc *svc;
};

struct btp_svc {
    unsigned char f0[8];
    void *f8;
    unsigned char fc;
    unsigned char fd[3];
    const unsigned char *uuid;
    unsigned short f14;
    unsigned char f16[2];
    void (*cb)(struct btp_svcEv *e);
    unsigned char f1c[0x2a - 0x1c];
    unsigned short state;
    unsigned short attr;
    unsigned char f2e;
    unsigned char f2f;
    int type;
    unsigned short len;
    unsigned char f36[2];
    unsigned char *val;
    unsigned char f3c[0x74 - 0x3c];
};

struct btp_dev {
    struct dl link;
    unsigned char sub[0x1e8 - 8];
    struct btp_conn *pending;
    unsigned short f1ec;
    unsigned short f1ee;
    unsigned short f1f0;
    unsigned char f1f2;
    unsigned char open;
    unsigned char f1f4[0x1fc - 0x1f4];
    void *f1fc;
    struct btp_cfg *cfg;
    unsigned char f204[0x238 - 0x204];
    unsigned char f238;
    unsigned char f239[3];
    int f23c;
    int f240;
    unsigned short f244;
    unsigned short f246;
    unsigned char f248[0x27c - 0x248];
    struct btp_svc svc;
    unsigned char found;
    unsigned char f2f1[3];
};

struct btp_peer {
    struct dl link;
    unsigned char id;
    unsigned char f9[3];
    int fc;
    unsigned char f10;
    unsigned char f11;
    unsigned char f12[2];
};

struct btp_ev {
    unsigned char f0[12];
    unsigned short fc;
    int f10;
    unsigned char f14;
    unsigned char f15[3];
    struct btp_dev *f18;
};

struct btp_msg {
    unsigned char type;
    unsigned short f2;
    int f4;
    unsigned char f8;
    union {
        void *fc;
    };
};

struct btp_sub {
    unsigned char f0[8];
    unsigned char f8;
    unsigned char role;
    unsigned char fa;
    unsigned char fb;
    unsigned char state;
    unsigned char fd[3];
    unsigned short mtu;
    unsigned char f12[0x1c - 0x12];
    void *f1c;
    struct dl caps;
    unsigned char f28[0x44 - 0x28];
};

struct btp_pkt {
    struct dl link;
    void *data;
    unsigned short total;
    unsigned short len;
    unsigned char f10[8];
    unsigned char *frag;
    unsigned short chunk;
    unsigned char f1e;
    unsigned char f1f;
    int f20;
    unsigned char f24[0x2f - 0x24];
    unsigned char hl;
    unsigned char f30[0x3c - 0x30];
    unsigned char f3c[0x48 - 0x3c];
    unsigned char frags;
    unsigned char f49[3];
    unsigned short f4c;
    unsigned short f4e;
};

struct btp_conn {
    struct dl link;
    unsigned char role;
    unsigned char f9[3];
    void (*cb)(struct btp_conn *c, struct btp_msg *m);
    struct btp_dev *dev;
    struct btp_sub sub;
    unsigned char f58[0x98 - 0x58];
    struct dl txq;
    unsigned char fa0[4];
    unsigned short fa4;
    unsigned char fa6[2];
    int fa8;
    int fac;
    unsigned char fb0;
    unsigned char fb1[0xf0 - 0xb1];
    unsigned short ff0;
    unsigned char ff2[2];
    unsigned char evData[20];
    struct btp_ev ev;
    unsigned char flags;
    unsigned char f125[3];
    struct dl rxq;
    struct btp_peer *peer;
    struct bt_timer timer;
};

struct btpool {
    struct dl free;
    struct dl used;
    struct btp_dev ent[7];
    struct btp_dev *cur;
    unsigned char f14c0[0x14d8 - 0x14c0];
    unsigned char n0;
    unsigned char n1;
    unsigned char f14da[2];
    struct dl conns;
};

struct btpool_bufs {
    struct dl used;
    struct btpool_buf buf[8];
};

struct btp_sdpRec {
    struct dl dl;
    unsigned char nattr;
    void *attrs;
    int f10;
};

struct btp_sdp {
    unsigned char attrs[84];
    struct btp_sdpRec rec;
    unsigned char f68[0x7c - 0x68];
};

struct btp_glob {
    unsigned char f0[0xcc];
    struct btp_sdp sdp[2];
};

extern struct btp_state {
    struct btp_dev *cur;
} btp_state __asm__("d_083ea798");
extern struct btp_glob btp_glob __asm__("d_083ea79c");
extern struct btpool btpool __asm__("d_083e92dc");
extern struct dl btpool_used __asm__("d_083e92e4");
extern unsigned char btpool_n0 __asm__("d_083ea7b4");
extern unsigned char btpool_n1 __asm__("d_083ea7b5");
extern struct btpool_bufs btpool_bufs __asm__("d_083ea7b8");
extern struct dl btpool_bufFree __asm__("d_083ea860");

#endif
