/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciMsg {
    int st;
    unsigned short handle;
    char pad6[2];
    struct dl *buf;
};

struct bt_hciCmdBuf {
    struct dl dl;
    unsigned char op[2];
    unsigned char st;
    unsigned char data[1];
};

struct bt_hciPk {
    unsigned char code;
    unsigned char len;
    char pad2[2];
    void *data;
};

struct bt_hciEv {
    unsigned char code;
    char pad1[3];
    void *reg;
    union {
        unsigned short op;
    } u;
    unsigned char st;
    char padb;
    struct dl *data;
    char pad10[0x10];
};

struct bt_hciCmdSt {
    char pad0[0x38];
    int busy;
};

extern struct bt_hciCmdSt bt_hciCmdSt __asm__("d_083d8e68");
extern unsigned char bt_hciState __asm__("d_083d6ee5");
extern unsigned short bt_lastErr __asm__("d_083d8e58");

struct bt_sco *bt_scoByHandle(int h) __asm__("FUN_081f1f08");
void bt_scoDataEvent(unsigned char ev, struct bt_hciMsg *m) __asm__("FUN_081f233c");
void bt_aclRx(struct dl *buf, unsigned short handle) __asm__("FUN_082284e8");
void bt_l2txDone(struct dl *p, int n, unsigned short handle) __asm__("FUN_082281e4");
struct dl *bt_aclAlloc(unsigned short handle) __asm__("FUN_08228370");
unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
void bt_hciKick(void) __asm__("FUN_081ebc34");
void bt_hciInitSeq(unsigned char step) __asm__("FUN_081ed110");
int bt_hciEvRx(unsigned char code, unsigned char len, void *p) __asm__("FUN_081ec4e8");
void bt_hciResetDone(struct bt_hciMsg *m) __asm__("FUN_081ed2d4");
void bt_hciReset(void) __asm__("FUN_081ecaa0");
void bt_hciNotifyAll(void) __asm__("FUN_081ec30c");
int db_close(void) __asm__("FUN_081e1de4");

void bt_hciCoreEvent(unsigned char ev, struct bt_hciMsg *m) __asm__("FUN_081ed320");

void bt_hciCoreEvent(unsigned char ev, struct bt_hciMsg *m)
{
    struct bt_hciCmdBuf *b;
    struct bt_hciEv e;
    struct dl *r;
    struct dl *n;
    struct dl *h;
    struct dl *h2;
    unsigned char *p;

    switch (ev) {
    case 2:
        if (bt_scoByHandle(m->handle) != 0)
            bt_scoDataEvent(ev, m);
        else
            bt_aclRx(m->buf, m->handle);
        break;
    case 3:
        if (bt_scoByHandle(m->handle) != 0)
            bt_scoDataEvent(ev, m);
        else
            bt_l2txDone(m->buf, m->st, m->handle);
        break;
    case 4:
        h = &bt_glob.hq[0];
        bt_hciCmdSt.busy = 0;
        h2 = m->buf;
        h2->prev = 0;
        h2->next = 0;
        if (m->st == 0) {
            b = (struct bt_hciCmdBuf *)m->buf;
            e.code = 105;
            e.u.op = le16_get(b->op);
            e.st = b->st;
            e.data = (struct dl *)b->data;
            for (r = h->next, n = r->next; r != &bt_glob.hq[0]; r = n, n = r->next) {
                e.reg = r;
                ((struct bt_reg *)r)->cb(&e);
            }
        }
        if (bt_glob.f50 & 0x10) {
            bt_glob.f50 &= ~0x10;
            bt_hciKick();
        }
        if (bt_glob.f50 & 0x20) {
            bt_glob.f50 &= ~0x20;
            bt_hciInitSeq(3);
        }
        break;
    case 5:
        if (bt_scoByHandle(m->handle) != 0)
            bt_scoDataEvent(ev, m);
        else
            m->buf = bt_aclAlloc(m->handle);
        break;
    case 1:
        bt_hciEvRx(((struct bt_hciPk *)m->buf)->code, ((struct bt_hciPk *)m->buf)->len, ((struct bt_hciPk *)m->buf)->data);
        break;
    case 6:
        bt_hciResetDone(m);
        break;
    case 7:
        bt_hciState = 2;
        bt_lastErr = 0;
        bt_hciReset();
        bt_hciState = 0;
        bt_glob.f30 = 103;
        bt_hciNotifyAll();
        db_close();
        break;
    case 8:
        bt_glob.f30 = 102;
        bt_hciNotifyAll();
        bt_coreDeinit();
        break;
    }
}
