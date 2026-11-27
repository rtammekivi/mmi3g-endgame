#ifndef AVDT_CH_H
#define AVDT_CH_H
#include "dlist.h"

struct avdt_ch;
struct avdt_chTimer;

struct avdt_pkt {
    struct dl dl;
    unsigned char label;
    unsigned char nowait;
    unsigned char hdr;
    unsigned char hbuf[0x15 - 0xb];
    unsigned char sigLen;
    unsigned short sig;
    unsigned short len;
    unsigned char f1a[2];
    unsigned char *data;
};

struct avdt_chEv {
    unsigned char type;
    unsigned char f1[3];
    int r;
    unsigned char f8[12];
    void *p;
    unsigned char f18[4];
};

struct avdt_ch {
    unsigned char f0[4];
    unsigned short rlen;
    unsigned char f6[2];
    struct dl q;
    struct avdt_pkt *cur;
    unsigned char busy;
    unsigned char f15;
    unsigned short off;
    unsigned short chunk;
    unsigned char frag;
    unsigned char rstate;
    unsigned char rcnt;
    unsigned char f1d[0x20 - 0x1d];
    struct {
        unsigned char f0[8];
        unsigned char *data;
        unsigned short len;
        unsigned char fe[0x1f - 0xe];
        unsigned char hlen;
        unsigned char hdr[0x39 - 0x20];
    } pkt;
    unsigned short cid;
    unsigned char f5e[2];
    int tmo;
    unsigned char timer[8];
    int armed;
    void (*tmoCb)(struct avdt_chTimer *t);
    unsigned char f74[0x7c - 0x74];
    void (*cb)(struct avdt_ch *ch, struct avdt_chEv *e);
};

struct avdt_chTimer {
    unsigned char f0[8];
    struct avdt_ch *ch;
};

#endif
