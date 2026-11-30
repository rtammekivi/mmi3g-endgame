#ifndef OBAPP_H
#define OBAPP_H

struct obapp_h {
    void (*event)(unsigned char *ev);
    unsigned char idx;
    unsigned char f5[3];
    void (*cb)(unsigned char *ev);
    void *item[1];
    unsigned int nitem;
    unsigned char f14;
    unsigned char slot;
};

struct obapp_ent1 {
    unsigned char f0[8];
    void *ops;
    int fc;
    void *buf;
    unsigned short bufsz;
    unsigned char f16[0x14a - 0x16];
    signed char f14a;
    unsigned char f14b[0x158 - 0x14b];
    unsigned char sreg[0x29c - 0x158];
    unsigned char state;
    unsigned char active;
    unsigned char f29e[2];
    struct obapp_h *owner;
    unsigned int f2a4;
    unsigned char f2a8[0x3bc - 0x2a8];
    int conn;
    unsigned char f3c0[0x61c - 0x3c0];
    int pending;
    unsigned char f620;
    unsigned char id;
    unsigned char used;
    unsigned char f623;
    void *target;
    unsigned char f628[0x678 - 0x628];
    struct obapp_h *h[7];
    struct obapp_hdr {
        unsigned char id;
        char pad1[3];
        void *data;
        unsigned short len;
        char pada[2];
    } hdr[3];
};

struct obsrv;
struct obsrv_ops;

struct obapp_ent2 {
    unsigned char f0[8];
    struct obsrv_ops *ops;
    int fc;
    void *buf;
    unsigned short bufsz;
    unsigned char f16[0x20c - 0x16];
    int f20c;
    unsigned char f210[0x27c - 0x210];
    struct obapp_srvst {
        unsigned char f0[0x38];
        unsigned char state;
        unsigned char mode;
        unsigned char f3a[2];
        struct obsrv *owner;
    } st;
    unsigned char f2bc[0x4d9 - 0x2bc];
    unsigned char f4d9[0x520 - 0x4d9];
    unsigned char f520;
    unsigned char id;
    unsigned char used;
    unsigned char f523;
    int f524;
    unsigned char f528[0x63d - 0x528];
    unsigned char f63d[0x650 - 0x63d];
    struct obsrv *h[7];
    unsigned char f66c[0x690 - 0x66c];
};

extern struct obapp_pool1 {
    int init;
    unsigned char n;
    unsigned char f5[3];
    struct obapp_ent1 e[1];
    unsigned char f6c0[0x704 - 0x6c0];
} obapp_pool1 __asm__("d_083d664c");

extern struct obapp_pool2 {
    int init;
    unsigned char n;
    unsigned char f5[3];
    struct obapp_ent2 e[1];
    unsigned char f698[0x6dc - 0x698];
} obapp_pool2 __asm__("d_083d5f70");

#endif
