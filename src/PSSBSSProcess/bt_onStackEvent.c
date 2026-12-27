/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_stack_event {
    int type;
    union {
        char *addr;
        unsigned reason;
    };
    unsigned len;
    unsigned char *link;
};

struct bt_conn {
    int type;
    char *addr;
    char *name;
    unsigned char nameLen;
    unsigned char pad13[3];
    char *data;
    union {
        unsigned char *link;
        int handle;
    };
};

struct bt_slot {
    void *key;
    struct bt_conn *conn;
};

struct bt_name_req {
    char pad0[0x1c];
    void (*cb)(void *ev);
    unsigned char addr[6];
    char pad26[2];
    unsigned char psr;
    unsigned char psm;
    unsigned short clkoff;
};

struct bt_device_entry {
    char pad0[24];
    char name[0x12c - 24];
    int named;
};

extern const char bt_defaultPin[] __asm__("s_08385bf4");
extern struct bt_name_req bt_nameReq __asm__("d_083b875c");

int bt_stepStatus(int id) __asm__("FUN_081d6268");
int bt_stepRun(int id) __asm__("FUN_081d60a4");
int bt_stepConnect(int id) __asm__("FUN_081d63cc");
int bt_stepName(int id) __asm__("FUN_081d6d2c");
int bt_runAction(int id) __asm__("FUN_081d6e24");
int bt_stepLinkKey(int id) __asm__("FUN_081d6f20");
int bt_stepDiscovery(int id) __asm__("FUN_081d6660");
int bt_stepPair(int id) __asm__("FUN_081d6538");
int bt_releaseNamed(const void *name) __asm__("FUN_081d5e48");
unsigned bt_devIndex(const char *addr) __asm__("FUN_081e0994");
unsigned bt_devGetCount(void) __asm__("FUN_081e08b0");
struct bt_device_entry *bt_devGet(unsigned i) __asm__("FUN_081e08c8");
struct bt_slot *bt_getSlots(void) __asm__("FUN_081d5ebc");
void bt_onClose(void *ev) __asm__("FUN_081d5ed0");
int bt_notifyHandlers(void *arg) __asm__("FUN_081d5e68");
int bt_nameRequest(struct bt_name_req *r) __asm__("FUN_081f03f4");
int btmgr_pinReply(void *l, const char *pin, unsigned char len) __asm__("FUN_082027e8");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

void bt_onStackEvent(struct bt_stack_event *ev) __asm__("FUN_081d7044");

static inline void bt_addNamed(char *name)
{
    struct bt_named *e;

    if (bt_findNamed(name) == 0) {
        e = bt_findNamed(0);
        if (e) {
            StarRec_PAL_strcpy(e->name, name);
            e->used = 1;
        }
    }
}


static inline void bt_setReq(struct bt_name_req *r, unsigned char *link, void (*cb)(void *ev), int clkoff)
{
    memcpy(r->addr, link + 60, 6);
    r->cb = cb;
    r->clkoff = 0;
    r->psm = 0;
    r->psr = 0;
}

static inline void bt_addConn(void *key, struct bt_conn ev, int first)
{
    struct bt_slot *slot;
    struct bt_conn *c;
    int i;

    slot = bt_getSlots();
    __asm__ ("" : "=r" (i) : "0" (first));
    do {
        if (slot->conn == 0) {
            slot->conn = internStarRec_PAL_malloc(sizeof *c);
            if (slot->conn == 0)
                break;
            c = slot->conn;
            c->addr = internStarRec_PAL_malloc(StarRec_PAL_strlen(ev.addr) + 1);
            if (c->addr == 0)
                break;
            StarRec_PAL_memset(c->addr, 0, StarRec_PAL_strlen(ev.addr) + 1);
            StarRec_PAL_memcpy(c->addr, ev.addr, StarRec_PAL_strlen(ev.addr));
            if (ev.data) {
                c->data = internStarRec_PAL_malloc(StarRec_PAL_strlen(ev.data) + 1);
                if (c->data) {
                    StarRec_PAL_memset(c->data, 0, StarRec_PAL_strlen(ev.data) + 1);
                    StarRec_PAL_memcpy(c->data, ev.data, StarRec_PAL_strlen(ev.data));
                }
            } else
                c->data = 0;
            c->type = ev.type;
            c->link = ev.link;
            slot->key = key;
            break;
        }
    } while (++i < 7);
}

static inline char *bt_lookupName(unsigned idx, int *pin)
{
    char *n = 0;
    struct bt_device_entry *dev;

    if (idx < bt_devGetCount()) {
        *pin = 0;
        dev = bt_devGet(idx);
        if (dev && dev->named == 1)
            n = dev->name;
    }
    return n;
}

static inline int bt_requestName(unsigned char *link, struct bt_conn ev, int clk)
{
    bt_setReq(&bt_nameReq, link, bt_onClose, clk);
    bt_addConn(&bt_nameReq, ev, clk);
    return bt_nameRequest(&bt_nameReq) == 2 ? 0 : -1;
}

void bt_onStackEvent(struct bt_stack_event *ev)
{
    struct bt_conn out;
    int i;

    switch (ev->type) {
    case 1:
        for (i = 0; i < 5; i++)
            if (bt_entries[i].f4 == (void *)bt_stepStatus)
                bt_entries[i].len++;
        break;
    case 2:
    case 3:
    case 4:
        for (i = 0; i < 5; i++)
            if (bt_entries[i].f4 == (void *)bt_stepStatus)
                bt_entries[i].f8 = ev->type;
        break;
    case 5:
    case 6:
        for (i = 0; i < 5; i++)
            if (bt_entries[i].f4 == (void *)bt_stepRun)
                bt_entries[i].f8 = ev->type;
        break;
    case 7: {
        char *name = 0;
        unsigned idx;
        int pin;
        int ret;

        bt_addNamed(ev->addr);
        out.type = 8;
        out.addr = ev->addr;
        out.name = 0;
        out.nameLen = 0;
        out.data = (char *)ev->len;
        out.link = ev->link;
        idx = bt_devIndex(out.addr);
        name = bt_lookupName(idx, &pin);
        if (name == 0) {
            ret = bt_requestName(ev->link, out, (int)name);
            if (ret & pin)
                if (bt_notifyHandlers(&out) == 5)
                    btmgr_pinReply(ev->link, bt_defaultPin, 16);
        } else {
            out.name = name;
            out.nameLen = StarRec_PAL_strlen(name);
            bt_notifyHandlers(&out);
        }
        break;
    }
    case 15:
        out.type = 23;
        out.addr = ev->addr;
        bt_notifyHandlers(&out);
        break;
    case 16:
        out.type = 24;
        out.addr = ev->addr;
        bt_notifyHandlers(&out);
        break;
    case 17:
        out.type = 25;
        switch (ev->reason) {
        case 0:
            out.addr = (char *)0;
            break;
        case 5:
            out.addr = (char *)5;
            break;
        case 8:
            out.addr = (char *)8;
            break;
        case 19:
            out.addr = (char *)19;
            break;
        case 20:
            out.addr = (char *)20;
            break;
        case 21:
            out.addr = (char *)21;
            break;
        case 22:
            out.addr = (char *)22;
            break;
        case 26:
            out.addr = (char *)26;
            break;
        case 33:
            out.addr = (char *)33;
            break;
        case 41:
            out.addr = (char *)41;
            break;
        }
        out.name = (char *)ev->link;
        bt_notifyHandlers(&out);
        if (bt_releaseNamed(ev->link) == 0) {
            int mode;

            out.type = 14;
            out.addr = (char *)ev->link;
            switch (ev->len) {
            case 1:
                mode = 1;
                break;
            case 2:
                mode = 2;
                break;
            default:
                mode = 0;
                break;
            }
            out.name = (char *)mode;
            bt_notifyHandlers(&out);
        }
        break;
    case 8:
        out.type = 13;
        out.addr = ev->addr;
        bt_notifyHandlers(&out);
        bt_releaseNamed(ev->addr);
        break;
    case 11:
    case 12:
        for (i = 0; i < 5; i++)
            if (bt_entries[i].f4 == (void *)bt_stepConnect) {
                bt_entries[i].f8 = ev->type;
                bt_entries[i].f12 = (unsigned)ev->addr;
            }
        break;
    case 9:
    case 10:
        for (i = 0; i < 5; i++)
            if (bt_entries[i].f4 == (void *)bt_stepName || bt_entries[i].f4 == (void *)bt_runAction
                || bt_entries[i].f4 == (void *)bt_stepLinkKey || bt_entries[i].f4 == (void *)bt_stepDiscovery) {
                bt_entries[i].f8 = ev->type;
                bt_entries[i].f36 = (void *)ev->len;
                StarRec_PAL_memcpy(bt_entries[i].b16, ev->addr, ev->len > 20 ? 20 : ev->len);
            }
        break;
    case 13:
    case 14:
        for (i = 0; i < 5; i++)
            if (bt_entries[i].f4 == (void *)bt_stepPair) {
                bt_entries[i].f8 = ev->type;
                bt_entries[i].f48 = ev->len;
                bt_entries[i].list = (unsigned char *)ev->addr;
            }
        break;
    case 18:
        out.type = 1;
        bt_notifyHandlers(&out);
        break;
    case 19:
        out.type = 2;
        bt_notifyHandlers(&out);
        break;
    case 20:
        out.type = 39;
        bt_notifyHandlers(&out);
        break;
    }
}
