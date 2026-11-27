#ifndef BTCH_H
#define BTCH_H
#include "bttimer.h"

struct bt_ch;

struct bt_ch {
    char pad0[0x8];
    void *f8;
    short mtu;
    unsigned char f0e;
    unsigned char f0f;
    void *owner;
    struct bt_chReq {
        void *dl[2];
        void (*cb)(void *ev);
        void *addr;
        void *ctx;
        int f14;
    } req;
    char pad2c[0x50 - 0x2c];
    unsigned char st;
    unsigned char f51;
    unsigned char f52;
    unsigned char f53;
    unsigned char f54;
    char pad55[0x58 - 0x55];
    void *txq[2];
    struct bt_timer tmr[1];
    unsigned char f78;
    unsigned char f79;
    short f7a;
    short f7c;
    unsigned char f7e;
    unsigned char f7f;
    short f80;
};

#endif
