#ifndef BTL2P_H
#define BTL2P_H
#include "dlist.h"

struct btl2p_ev;

typedef int (*btl2p_cb)(void *ev, void *ctx);

struct btl2p {
    struct dl dl;
    void (*event)(struct btl2p_ev *ev);
    int fc;
    void *cb;
    void *ctx;
    char pad18[0xa0 - 0x18];
    unsigned int state;
    int link;
    int fa8;
    int *slot;
    unsigned short cid;
    char padb2[2];
    struct dl reg;
    void (*seccb)(void *ev);
    int secpsm;
    unsigned char secflags;
    char padc5[0xc8 - 0xc5];
    struct btl2p_tx {
        int f0;
        int f4;
        void *buf;
        unsigned short len;
        unsigned char f0e;
        char pad0f[0x1f - 0x0f];
        unsigned char f1f;
        char pad20[0x3c - 0x20];
    } tx;
};

struct btl2p_slot {
    struct btl2p *p;
    int ref[3];
};

struct btl2p_ev {
    unsigned char code;
    unsigned char reason;
    struct btl2p *port;
    int link;
    unsigned char status;
    char pad[19];
};

struct btl2p_uev {
    int code;
    void *a;
    void *b;
};

extern struct btl2p_slot btl2p_slots[2] __asm__("d_083c176c");
extern void *btl2p_ctx __asm__("d_083c178c");

void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void btl2p_event(struct btl2p_ev *ev) __asm__("FUN_0820cf0c");
void btl2p_reset(void) __asm__("FUN_0820ceac");
int btl2p_lnkRelease(struct btl2p *p, int link, int reason, int b) __asm__("FUN_081f0674");
int btl2p_lnkOpen(struct btl2p *p, void *addr, unsigned char *req, int *link) __asm__("FUN_081f0514");
int bt_l2Disconnect(unsigned short cid) __asm__("FUN_08227f88");
int bt_l2Send(unsigned short cid, struct btl2p_tx *tx) __asm__("FUN_08227e14");

#endif
