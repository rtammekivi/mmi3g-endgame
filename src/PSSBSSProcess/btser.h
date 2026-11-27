#include "obexlink.h"
#include "btport.h"

struct btser_intv {
    unsigned short max;
    unsigned short min;
};

struct btser_sniff {
    struct btser_intv intv;
    unsigned short attempt;
    unsigned short timeout;
    unsigned char mode;
};

struct btser_cfg {
    struct btser_sniff sniff;
    int f0c;
};

struct btser_info {
    struct btser_intv intv;
    unsigned short attempt;
    unsigned short timeout;
    int f8;
    unsigned char mode;
};

struct btser {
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
    struct btser_sniff sniff;
};

struct btser_secReg {
    struct dl dl;
    void (*cb)(void *ev);
    int ch;
    unsigned char flags;
};

struct btser_sdpRec {
    struct dl dl;
    unsigned char nattr;
    void *attrs;
    int f10;
};

extern void *btser_ctx __asm__("d_083c15bc");
extern int btser_refs __asm__("d_083b70b0");
extern struct btser_secReg btser_secReg __asm__("d_083c15c4");
extern struct btser_sdpRec btser_sdpRec __asm__("d_083c15d8");
extern char btser_sdpAttrs[] __asm__("d_083b70c4");
extern unsigned char btser_sdpChannel __asm__("d_083b70c1");
extern unsigned char btser_flag __asm__("d_083c15c0");
extern struct btser_cfg btser_cfg __asm__("d_083c1670");

char *btmgr_getLocalInfo(void) __asm__("FUN_08201c34");
void btser_event(struct btport_ev *ev) __asm__("FUN_0820c3c8");
int btser_portEvent(void *ev, void *ctx) __asm__("FUN_0820c600");
int btport_create(struct btport **pp, int (*cb)(void *ev, void *ctx), void *ctx) __asm__("FUN_0820b774");
int btport_isOpen(struct btport *p) __asm__("FUN_0820b894");
int btport_ctlOn(struct btport *p) __asm__("FUN_0820b918");
int btport_disconnect(struct btport *p) __asm__("FUN_0820b978");
int btport_send(struct btport *p, void *buf, unsigned short len) __asm__("FUN_0820b9f0");
int btport_flowOn(struct btport *p) __asm__("FUN_0820ba50");
unsigned int obex_linkConnect(struct obex_link *l) __asm__("FUN_081e7e04");
int obex_linkSniff(struct obex_link *l) __asm__("FUN_081e7ee4");
int obex_devResume(struct obex_dev *dev) __asm__("FUN_081f0f78");
int btser_lnkSniff(struct obex_dev *dev, struct btser_sniff *p) __asm__("FUN_081f0ef4");
int btser_lnkRelease(struct btser *s, struct obex_dev *dev, int reason, int b) __asm__("FUN_081f0674");
int btport_listen(struct btport *p, void *arg) __asm__("FUN_0820b8b4");
int btport_destroy(struct btport **pp, unsigned char *ch) __asm__("FUN_0820b7e8");
void bt_chConnEvent(void *ev) __asm__("FUN_081f3bf0");
int bt_secRegister(struct btser_secReg *s) __asm__("FUN_081f0a08");
int bt_regRemove2(struct btser_secReg *s) __asm__("FUN_081f0aac");
int btser_moduleSetCtx(struct btser_secReg *s, void *ctx) __asm__("FUN_08202a24");
int sppch_sdpAdd(struct btser_sdpRec *r) __asm__("FUN_081fa20c");
int sppch_sdpRemove(struct btser_sdpRec *r) __asm__("FUN_081fa124");
