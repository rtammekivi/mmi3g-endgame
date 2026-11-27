#ifndef AVDT_H
#define AVDT_H
#include "dlist.h"

struct avdt_cap {
    struct dl link;
    unsigned short id;
    unsigned char len;
    unsigned char fb;
    unsigned char *p;
};

struct avdt_pkt {
    struct dl link;
    void *data;
};

struct avdt_lev {
    unsigned char type;
    unsigned char f1[3];
    int f4;
    unsigned short f8;
    unsigned short fa;
    void *fc;
};

struct avdt_l2ev {
    unsigned char type;
    unsigned char f1;
    unsigned short cid;
    void *f4;
    unsigned char f8[4];
    unsigned short fc;
    unsigned short fe;
    void *f10;
};

struct avdt_lnk {
    unsigned short cid;
    unsigned char state;
    unsigned char f3;
    void (*cb)(struct avdt_lnk *l, struct avdt_lev *e);
    void *f8;
};

struct avdt_d8 {
    unsigned char type;
    unsigned char len;
    unsigned char f2[2];
    void *p;
};

struct avdt_sep {
    struct dl link;
    unsigned char f8;
    unsigned char f9;
    unsigned char seid;
    unsigned char fb;
    unsigned char used;
    unsigned char fd[3];
    struct avdt_lnk lnk;
    struct avdt_d8 *codec;
    struct dl caps;
    struct avdt_cap d1;
    unsigned char b1[12];
    struct avdt_d8 d2;
    unsigned char b2[8];
    struct avdt_d8 d3;
    struct avdt_cap d4;
    unsigned char b4[10];
    unsigned char b3[6];
    struct avdt_conn *conn;
    unsigned char f80;
};

struct avdt_buf {
    struct dl link;
    unsigned char label;
    unsigned char type;
    unsigned char fa;
    unsigned char fb[0x15 - 0xb];
    unsigned char f15;
    unsigned short sig;
    unsigned short len;
    unsigned char f1a[2];
    unsigned char *p;
};

struct avdt_sep;
struct avdt_conn;

struct avdt_tlv {
    unsigned char cat;
    unsigned char f1[3];
    unsigned char f4;
    unsigned char f5;
    unsigned char f6[2];
    unsigned char *f8;
    unsigned short fc;
    unsigned char fe;
    unsigned char ff;
    unsigned char *f10;
};

struct avdt_cev {
    unsigned char type;
    unsigned char f1[3];
    void *c;
    void *sep;
    unsigned short len;
    unsigned char fe[2];
    void *data;
    unsigned char f14;
    unsigned char f15[3];
    void *p;
};

struct avdt_conn {
    struct dl link;
    struct avdt_lnk lnk;
    unsigned char ch[0x94 - 0x14];
    unsigned char label;
    unsigned char rlabel;
    unsigned char f96[2];
    struct avdt_buf *cmd;
    struct avdt_buf *rsp;
    struct dl q;
    struct avdt_sep *sep;
    int fac;
    unsigned short pend;
    unsigned short fb2;
    int held;
    unsigned char fb8;
    unsigned char busy;
    unsigned char fba[2];
    unsigned char buf[0x100];
    unsigned char need;
    unsigned char have;
    unsigned char f1be[2];
    unsigned char *rp;
    unsigned char f1c4[2];
    unsigned char state;
    unsigned char f1c7;
    struct avdt_tlv tlv;
    void (*cb)(struct avdt_conn *c, struct avdt_cev *e);
};


struct avdt_psm {
    void (*cb)(void);
    unsigned short psm;
    unsigned short mtu;
    unsigned short f8;
};

extern struct avdt {
    struct dl seps;
    struct dl conns;
    void (*h[6])(struct avdt_lnk *l, struct avdt_l2ev *e);
    struct avdt_psm psm;
    unsigned short nseps;
    unsigned short f36;
    struct avdt_buf bufs[4];
} avdt __asm__("d_083ea95c");

extern struct dl avdt_conns __asm__("d_083ea964");
extern unsigned char avdt_mem[4][0x20a] __asm__("d_083eaa14");
extern struct dl avdt_free __asm__("d_083eb23c");

int avdt_lnkBusy(struct avdt_lnk *l) __asm__("FUN_0821d15c");
#endif
