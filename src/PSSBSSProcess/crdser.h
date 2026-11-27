#ifndef CRDSER_H
#define CRDSER_H

#include "obexlink.h"
#include "btport.h"

struct crdser_intv {
    unsigned short max;
    unsigned short min;
};

struct crdser_sniff {
    struct crdser_intv intv;
    unsigned short attempt;
    unsigned short timeout;
    unsigned char mode;
};

struct crdser_cfg {
    struct crdser_sniff sniff;
    int f0c;
};

struct crdser_info {
    struct crdser_intv intv;
    unsigned short attempt;
    unsigned short timeout;
    int f8;
    unsigned char mode;
};

struct crdser {
    struct dl dl;
    void (*event)(struct btport_ev *ev);
    int fc;
    struct obex_link link;
    int f94;
    int (*cb)(void *ev, void *ctx);
    void *ctx;
    int fa0;
    struct btport *port;
    struct obex_dev *dev;
    int fac;
    struct crdser_sniff sniff;
};

struct crdser_secReg {
    struct dl dl;
    void (*cb)(void *ev);
    int ch;
    unsigned char flags;
};

struct crdser_sdpRec {
    struct dl dl;
    unsigned char nattr;
    void *attrs;
    int f10;
};

extern void *crdser_ctx __asm__("d_083d355c");
extern unsigned char crdser_flag __asm__("d_083d3560");
extern struct crdser_cfg crdser_cfg __asm__("d_083d354c");
extern int crdser_refs __asm__("d_083b73f4");
extern struct crdser_secReg crdser_secReg __asm__("d_083d3564");
extern struct crdser_sdpRec crdser_sdpRec __asm__("d_083d3578");

char *btmgr_getLocalInfo(void) __asm__("FUN_08201c34");
void crdser_event(struct btport_ev *ev) __asm__("FUN_082123b4");
int crdser_portEvent(void *ev, void *ctx) __asm__("FUN_0821264c");
int btport_create(struct btport **pp, int (*cb)(void *ev, void *ctx), void *ctx) __asm__("FUN_0820b774");
int btport_isOpen(struct btport *p) __asm__("FUN_0820b894");
int btport_ctlOn(struct btport *p) __asm__("FUN_0820b918");
int btport_ctlOff(struct btport *p) __asm__("FUN_0820b948");
int btport_disconnect(struct btport *p) __asm__("FUN_0820b978");
int btport_send(struct btport *p, void *buf, unsigned short len) __asm__("FUN_0820b9f0");
int btport_flowOn(struct btport *p) __asm__("FUN_0820ba50");
unsigned int obex_linkConnect(struct obex_link *l) __asm__("FUN_081e7e04");
int obex_linkSniff(struct obex_link *l) __asm__("FUN_081e7ee4");
int obex_devResume(struct obex_dev *dev) __asm__("FUN_081f0f78");
int crdser_lnkSniff(struct obex_dev *dev, struct crdser_sniff *p) __asm__("FUN_081f0ef4");
int crdser_lnkDrop(struct crdser *s, struct obex_dev *dev) __asm__("FUN_081f077c");
int crdser_lnkRelease(struct crdser *s, struct obex_dev *dev, int reason, int b) __asm__("FUN_081f0674");
int btport_listen(struct btport *p, void *arg) __asm__("FUN_0820b8b4");
int btport_destroy(struct btport **pp, unsigned char *ch) __asm__("FUN_0820b7e8");
void bt_chConnEvent(void *ev) __asm__("FUN_081f3bf0");
int bt_secRegister(struct crdser_secReg *s) __asm__("FUN_081f0a08");
int bt_regRemove2(struct crdser_secReg *s) __asm__("FUN_081f0aac");
int crdser_moduleSetCtx(struct crdser_secReg *s, void *ctx) __asm__("FUN_08202a24");
int sppch_sdpAdd(struct crdser_sdpRec *r) __asm__("FUN_081fa20c");
int sppch_sdpRemove(struct crdser_sdpRec *r) __asm__("FUN_081fa124");

#endif
