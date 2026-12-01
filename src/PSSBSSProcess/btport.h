#include "btch.h"

struct btport {
    int f0;
    int f4;
    void (*event)(struct btport_ev *ev);
    int fc;
    int (*cb)(void *ev, void *ctx);
    void *ctx;
    unsigned int state;
    int link;
    struct bt_ch ch;
    struct btport_tx {
        int f0;
        int f4;
        void *buf;
        unsigned short len;
    } tx;
    char padb4[0xe0 - 0xb4];
    long opened;
    unsigned char fe4;
};

struct btport_uev {
    int code;
    int a;
    int b;
};

struct btport_ev {
    unsigned char code;
    unsigned char reason;
    struct btport *port;
    int link;
    unsigned char status;
    char pad[19];
};

extern void *btport_ctx __asm__("d_083c15b8");

void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void btport_event(struct btport_ev *ev) __asm__("FUN_0820bb0c");
struct btport_chEv;
void btport_chEvent(struct bt_ch *ch, struct btport_chEv *e) __asm__("FUN_0820bc48");
int bt_chOpen(struct bt_ch *c, void *arg, unsigned char n) __asm__("FUN_081f389c");
int bt_chSendCtl(struct bt_ch *c, int on) __asm__("FUN_081f3e80");
int bt_chResume(struct bt_ch *c) __asm__("FUN_081f3dbc");
int bt_chWrite(struct bt_ch *c, struct btport_tx *tx) __asm__("FUN_081f3ee8");
int bt_chFlow(struct bt_ch *c, int on) __asm__("FUN_081f4234");
void *bt_chInfo(struct bt_ch *c) __asm__("FUN_081f430c");
int btport_lnkDrop(struct btport *p, int link) __asm__("FUN_081f077c");
int btport_lnkRelease(struct btport *p, int link, int reason, int b) __asm__("FUN_081f0674");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int bt_chAccept(int link, unsigned char srv, struct bt_ch *c, unsigned char n) __asm__("FUN_081f3ca8");
int btport_lnkOpen(struct btport *p, void *addr, unsigned char *req, int *link) __asm__("FUN_081f0514");
void btport_release(struct btport *p) __asm__("FUN_0820bac0");
