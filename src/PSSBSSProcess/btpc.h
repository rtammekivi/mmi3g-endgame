#ifndef BTPC_H
#define BTPC_H
#include "obexlink.h"
#include "btport.h"

struct btpc {
    struct dl dl;
    void (*event)(struct btport_ev *ev);
    int fc;
    struct obex_link link;
    int f94;
    int (*cb)(void *ev, void *ctx);
    void *ctx;
    int state;
    struct btport *port;
    int fa8;
    int fac;
};

extern unsigned char btpc_flag __asm__("d_083c1794");
extern void *btpc_ctx __asm__("d_083c1790");
extern int btpc_refs __asm__("d_083b70e8");
extern struct btpc_sdpRec {
    struct dl dl;
    unsigned char nattr;
    void *attrs;
    int f10;
} btpc_sdpRec __asm__("d_083c1798");
extern char btpc_sdpAttrs[] __asm__("d_083b70fc");
extern unsigned char btpc_sdpChannel __asm__("d_083b70f9");

void btpc_event(struct btport_ev *ev) __asm__("FUN_0820da1c");
int btpc_portEvent(void *ev, void *ctx) __asm__("FUN_0820dc7c");
int btport_create(struct btport **pp, int (*cb)(void *ev, void *ctx), void *ctx) __asm__("FUN_0820b774");
int btport_ctlOn(struct btport *p) __asm__("FUN_0820b918");
int btport_ctlOff(struct btport *p) __asm__("FUN_0820b948");
int btport_disconnect(struct btport *p) __asm__("FUN_0820b978");
int btport_send(struct btport *p, void *buf, unsigned short len) __asm__("FUN_0820b9f0");
int btport_flowOn(struct btport *p) __asm__("FUN_0820ba50");
unsigned int obex_linkConnect(struct obex_link *l) __asm__("FUN_081e7e04");

int obex_linkSniff(struct obex_link *l) __asm__("FUN_081e7ee4");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int btport_listen(struct btport *p, void *arg) __asm__("FUN_0820b8b4");
int btport_destroy(struct btport **pp, unsigned char *ch) __asm__("FUN_0820b7e8");
int btpc_lnkDrop(struct btpc *p, int link) __asm__("FUN_081f077c");
int btpc_lnkRelease(struct btpc *p, int link, int reason, int b) __asm__("FUN_081f0674");
int sppch_sdpAdd(struct btpc_sdpRec *r) __asm__("FUN_081fa20c");
int sppch_sdpRemove(struct btpc_sdpRec *r) __asm__("FUN_081fa124");

struct btpc_addr {
    unsigned char b[6];
};

struct btpc_addr btpc_str2addr(const char *s) __asm__("FUN_081e981c");
int btpc_lnkOpen(struct btpc *p, struct btpc_addr *addr, unsigned char *req, int *link) __asm__("FUN_081f0514");

#endif
