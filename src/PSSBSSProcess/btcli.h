#ifndef BTCLI_H
#define BTCLI_H
#include "dlist.h"
#include "btch.h"

struct btcli_ev;

struct btcli {
    struct dl dl;
    void (*event)(struct btcli_ev *ev);
    int fc;
    int (*cb)(void *ev, void *ctx);
    void *ctx;
    char pad18[0xa0 - 0x18];
    unsigned int state;
    int link;
    unsigned char srv;
    char pada9[3];
    struct bt_ch ch;
    struct btcli_tx {
        int f0;
        int f4;
        void *buf;
        unsigned short len;
    } tx;
    char pad140[0x16c - 0x140];
};

struct btcli_ev {
    unsigned char code;
    unsigned char reason;
    struct btcli *cli;
    int link;
    unsigned char status;
    char pad[19];
};

extern void *btcli_ctx __asm__("d_083c16f4");

struct btcli_uev {
    int code;
    int a;
    int b;
};

void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void btcli_event(struct btcli_ev *ev) __asm__("FUN_0820c83c");
int btcli_notify(struct btcli *c, struct btcli_uev *ev, void *ctx) __asm__("FUN_0820c810");
int btcli_disconnect(struct btcli *c) __asm__("FUN_0820cb7c");
int btcli_lnkDrop(struct btcli *c, int link) __asm__("FUN_081f077c");
int bt_chResume(struct bt_ch *c) __asm__("FUN_081f3dbc");

int btcli_lnkRelease(struct btcli *c, int link, int reason, int b) __asm__("FUN_081f0674");
int btcli_lnkOpen(struct btcli *c, void *addr, unsigned char *req, int *link) __asm__("FUN_081f0514");
int bt_chWrite(struct bt_ch *c, struct btcli_tx *tx) __asm__("FUN_081f3ee8");
int bt_chFlow(struct bt_ch *c, int on) __asm__("FUN_081f4234");

#endif
