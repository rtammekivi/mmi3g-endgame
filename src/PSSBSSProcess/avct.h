#ifndef AVCT_H
#define AVCT_H
#include "dlist.h"

struct avct_ev {
    unsigned char type;
    unsigned char f1[3];
    void *p;
    unsigned char f8[4];
    unsigned short fc;
    unsigned char fe[2];
    void *f10;
};

struct avct_msg {
    unsigned char type;
    unsigned char f1;
    unsigned short f2;
    void *p;
};

struct avct_sm {
    unsigned short f0;
    unsigned char state;
    unsigned char f3;
    void (*cb)(struct avct_sm *s, struct avct_msg *m);
    void *p;
};

struct avct_pkt {
    struct dl link;
    unsigned char f8;
    unsigned char f9;
    unsigned char fa;
    unsigned char fb;
    unsigned char fc;
    unsigned char len;
    unsigned char data[6];
    unsigned short f14;
    unsigned char rsp;
    unsigned char f17;
    int f18;
};

struct avct_frame {
    unsigned char f0[8];
    unsigned char f8;
    unsigned char f9;
    unsigned char fa;
    unsigned char fb;
    unsigned char fc;
    unsigned char fd;
    unsigned char data[7];
    unsigned char f15;
    unsigned short f16;
    unsigned short f18;
    unsigned char f1a[2];
    int f1c;
};

struct avct_chan {
    struct dl link;
    struct dl txq;
    struct avct_sm sm;
    unsigned char l2[0x9c - 0x1c];
    struct avct_pkt *cur;
    struct avct_rx {
        unsigned char f0[8];
        unsigned char label;
        unsigned char ctype;
        unsigned char subunit;
        unsigned char id;
        unsigned char op;
        unsigned char fd[0x14 - 0xd];
        unsigned short len;
        unsigned char f16[2];
        unsigned char *data;
        int last;
    } rx;
    struct avct_frame fr0;
    struct avct_frame fr1;
    unsigned char f100[2];
    unsigned char busy;
    unsigned char f103;
    void *cb;
};

struct avct_psm {
    void (*cb)(void);
    unsigned short psm;
    unsigned short mtu;
    unsigned short f8;
};

extern struct avct {
    struct dl chans;
    void (*h[6])(struct avct_sm *s, struct avct_ev *e);
    struct avct_psm psm;
} avct __asm__("d_083d5e7c");

int avct_smBusy(struct avct_sm *s) __asm__("FUN_0821b7a4");
void avct_smClose(struct avct_sm *s) __asm__("FUN_0821b3bc");
#endif
