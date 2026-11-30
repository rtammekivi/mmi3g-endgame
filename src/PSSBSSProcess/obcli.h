#ifndef OBCLI_H
#define OBCLI_H
#include "dlist.h"

struct obcli {
    struct dl dl;
    void *f8;
    unsigned char fc[8];
    void (*timeout)(void *c);
    unsigned short tmo;
    unsigned char f1a;
    unsigned char f1b[0x90 - 0x1b];
    unsigned char chan;
    unsigned char f91[3];
    unsigned char f94[8];
    void *f9c;
    unsigned char nattr;
    unsigned char fa1[3];
    void *attrs;
    unsigned short alen;
    unsigned char faa[2];
    void (*cb)(void *ev);
    unsigned char fb0[0xbe - 0xb0];
    unsigned short fbe;
    unsigned char fc0[2];
    unsigned char fc2;
    unsigned char fc3[0x108 - 0xc3];
    int found;
    unsigned char uuid[0x12];
    unsigned char f11e[2];
    unsigned char f120[0xe];
    unsigned char f12e;
    unsigned char f12f[0x288 - 0x12f];
    unsigned short f288;
    unsigned short f28a;
    void (*ucb)(struct obcli *c, void *res);
    unsigned short f290;
    unsigned char f292;
    unsigned char f293[0x298 - 0x293];
    int f298;
    unsigned char f29c[0x3b2 - 0x29c];
    unsigned short f3b2;
    unsigned char f3b4;
    unsigned char f3b5[7];
    unsigned char f3bc;
    unsigned char f3bd;
    unsigned char f3be[8];
    unsigned char f3c6;
    unsigned char f3c7;
};

struct obcli_tx {
    struct dl dl;
    unsigned char *buf;
    unsigned short len;
    unsigned char flags;
    char padf[0x3c - 0xf];
    unsigned char data[0x168 - 0x3c];
    unsigned short left;
    unsigned short mtu;
};

struct obcli_sdp {
    unsigned char f0[0x2a];
    unsigned short state;
    unsigned short f2c;
    unsigned char f2e;
    unsigned char f2f;
    int type;
    unsigned short len;
    unsigned char f36[2];
    unsigned char *val;
};

extern struct {
    struct dl list;
    void (*open)(struct obcli *c, unsigned char *ev);
    void (*event)(struct obcli *c, unsigned char *ev);
    void (*conf)(struct obcli *c, unsigned char *ev);
    void (*close)(struct obcli *c, unsigned char *ev);
    unsigned char f18;
    unsigned char f19[3];
} obcli_tab __asm__("d_083d6d50");
#endif
