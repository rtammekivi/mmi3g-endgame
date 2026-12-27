#include "obexlink.h"

struct sppch_buf {
    struct dl dl;
    unsigned char *data;
    unsigned short len;
};

struct sppch_evt {
    unsigned char type;
    char pad1[3];
    int f4;
    unsigned char idx;
    char pad9[3];
    int fc;
    unsigned char f10;
    char pad11[3];
    union {
        int i;
        struct {
            unsigned short id;
            unsigned short ver;
        } proto;
        unsigned char b;
    } f14;
    unsigned short f18;
};

struct sppch_chan {
    int inuse;
    unsigned char state;
    unsigned char f5;
    char pad6[2];
    int f8;
    int fc;
    unsigned short f10;
    unsigned char f12;
    char pad13[9];
    char f1c[0x108];
    void *f124;
    unsigned char f128;
    unsigned char f129;
    char pad12a[2];
    char f12c[8];
    int f134;
    char pad138[0x68];
    int f1a0;
    void *f1a4;
    char f1a8[0x10];
    struct obex_link link;
    char pad23c[4];
    void (*f240)(struct sppch_evt *e);
    struct sppch_evt evt;
    char pad260[0x28];
};

struct sppch {
    int f0;
    char pad4[0x10];
    unsigned char f14[2];
    char pad16[0x56];
    char f6c[0x3f];
    char fab;
    struct dl pool;
    char padb4[0x3bc];
    struct sppch_chan ch[2];
};

extern struct sppch sppch __asm__("d_083d54bc");
