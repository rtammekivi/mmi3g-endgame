/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_req {
    int op;
    void *a;
    int b;
    union {
        int c;
        void *cp;
    };
    union {
        int d;
        unsigned char n;
    };
    void *p;
    unsigned char b24;
};

struct bt_inqDev {
    char pad[24];
    unsigned char found;
    char pad2[251];
};

struct bt_ctlLink {
    char pad[0x3c];
    unsigned int lap;
    unsigned short nap;
};

struct bt_ioh;

int btmgr_inquiryStart(void *cb, unsigned char num, unsigned char len) __asm__("FUN_08202338");
int bt_stepStatus(int id) __asm__("FUN_081d6268");
int bt_stepAbort(int id) __asm__("FUN_081d6300");
int bt_stepRun(int id) __asm__("FUN_081d60a4");
int bt_stepConnect(int id) __asm__("FUN_081d63cc");
int bt_stepSetMode(int id) __asm__("FUN_081d6c58");
int bt_stepReset(int id) __asm__("FUN_081d6cc8");
int btmgr_pinReply(void *l, unsigned char *pin, unsigned char len) __asm__("FUN_082027e8");
int bt_addrFormat(unsigned lap, unsigned short nap, char *buf) __asm__("FUN_0820230c");
int bt_devProfileState(const char *addr, int mode) __asm__("FUN_081e0f34");
int bt_stepLocalName(int id) __asm__("FUN_081d6bfc");
int bt_stepGenPin(int id) __asm__("FUN_081d5fdc");
int bt_stepFinish(int id) __asm__("FUN_081d6360");
int bt_stepName(int id) __asm__("FUN_081d6d2c");
int bt_runAction(int id) __asm__("FUN_081d6e24");
int bt_stepLinkKey(int id) __asm__("FUN_081d6f20");
int bt_stepPair(int id) __asm__("FUN_081d6538");
int bt_stepDiscovery(int id) __asm__("FUN_081d6660");
int btmgr_setScanMode(void *mode, int *discoverable) __asm__("FUN_08202bf0");
int btmgr_setScanFlags(void *flags, int *discoverable) __asm__("FUN_08202c44");
int btmgr_connect(const char *addr) __asm__("FUN_08202404");
int btmgr_connectProfile(void *addr, int a, int b) __asm__("FUN_082024e8");

int bt_ctl(struct bt_ioh *h, struct bt_req *r) __asm__("FUN_081d7cb4");

static struct bt_entry *bt_findFree(void)
{
    struct bt_entry *e = 0;
    int i;

    for (i = 0; i < 5; i++) {
        if (bt_entries[i].f4 == 0) {
            e = &bt_entries[i];
            break;
        }
    }
    return e;
}

int bt_ctl(struct bt_ioh *h, struct bt_req *r)
{
    int ret = -1;
    struct bt_entry *e;
    int i;
    char buf[20];
    int mode;
    int flags;

    if (h == 0)
        return -1;
    e = bt_findFree();
    if (e == 0)
        return -2;
    switch (r->op) {
    case 0: {
        struct bt_inqDev *d = r->p;

        if (d != 0)
            for (i = 0; i < r->c; i++, d++)
                d->found = 0;
        ret = -3;
        if (btmgr_inquiryStart(r->p, r->c, r->d) != 0)
            break;
        e->f8 = 0;
        e->f4 = (void (*)(int))bt_stepStatus;
        e->len = 0;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    }
    case 1:
        e->f4 = (void (*)(int))bt_stepAbort;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    case 2:
        e->f4 = (void (*)(int))bt_stepRun;
        e->f8 = 0;
        e->len = r->c;
        e->mode = r->d;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    case 15:
        for (i = 0; i < 5; i++)
            if (bt_entries[i].f4 == (void (*)(int))bt_stepRun)
                bt_entries[i].len = -1;
        ret = 0;
        break;
    case 3:
        e->f4 = (void (*)(int))bt_stepConnect;
        e->f8 = 0;
        e->mode = r->c;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    case 9:
        if (r->c == 0 || (unsigned)StarRec_PAL_strlen((const char *)r->c) > 18) {
            ret = -1;
            break;
        }
        e->f4 = (void (*)(int))bt_stepSetMode;
        e->f8 = 0;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        StarRec_PAL_memcpy(&e->mode, (void *)r->c, 18);
        ret = 0;
        break;
    case 10:
        e->f4 = (void (*)(int))bt_stepReset;
        e->f8 = 0;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    case 5:
        ret = -2;
        if (btmgr_pinReply((void *)r->c, r->a, r->b) != 0)
            break;
        bt_addrFormat(((struct bt_ctlLink *)r->c)->lap, ((struct bt_ctlLink *)r->c)->nap, buf);
        bt_devProfileState(buf, r->b > 15 ? 2 : 1);
        ret = 0;
        break;
    case 7:
        e->f4 = (void (*)(int))bt_stepLocalName;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    case 8:
        e->f4 = (void (*)(int))bt_stepGenPin;
        e->len = r->c;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    case 4:
        e->f4 = (void (*)(int))bt_stepFinish;
        e->len = r->c;
        e->mode = r->d;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    case 11:
        e->f4 = (void (*)(int))bt_stepName;
        e->f8 = 0;
        e->mode = r->c;
        e->b48 = r->n;
        e->b70 = r->b24;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        StarRec_PAL_memcpy(e->name, r->p, r->n);
        ret = 0;
        break;
    case 12:
        e->f4 = (void (*)(int))bt_runAction;
        e->f8 = 0;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    case 13:
        e->f4 = (void (*)(int))bt_stepLinkKey;
        e->f8 = 0;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        StarRec_PAL_memcpy(&e->mode, r->cp, 18);
        ret = 0;
        break;
    case 6:
        e->f4 = (void (*)(int))bt_stepPair;
        e->f8 = 0;
        e->callback = r->a;
        if (r->c)
            e->mode = 1;
        else
            e->mode = 0;
        if (r->d)
            e->f48 = 1;
        else
            e->f48 = 0;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    case 14:
        e->f4 = (void (*)(int))bt_stepDiscovery;
        e->callback = r->a;
        e->ctx = (void *)r->b;
        ret = 0;
        break;
    case 16:
        btmgr_setScanMode(r->a, &mode);
        ret = mode == 1;
        break;
    case 20:
        r->a = bt_services;
        r->b = 18;
        ret = 0;
        break;
    case 19:
        ret = -1;
        if (btmgr_setScanFlags(&r->a, &flags) != 0)
            break;
        ret = flags == 1;
        break;
    case 17:
        if (btmgr_connect(r->a) != 0)
            break;
        ret = 0;
        break;
    case 18:
        if (btmgr_connectProfile(r->a, r->b, r->c) != 0)
            break;
        ret = 0;
        break;
    default:
        ret = -4;
        break;
    }
    return ret;
}
