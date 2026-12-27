/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-rerun-cse-after-loop */
#include "btstack.h"
#include "btcore.h"

unsigned short bt_connFind(unsigned short h) __asm__("FUN_081eb864");

struct bt_connEv {
    int type;
    unsigned short handle;
    struct dl *pkt;
};

int bt_connRemove(unsigned short h) __asm__("FUN_081eba18");

int bt_connRemove(unsigned short h)
{
    unsigned int i;
    unsigned char fl;
    struct bt_connEv e;
    struct dl *q;

    i = bt_connFind(h);
    if (i == 0xffff)
        return 1;
    fl = bt_glob.conn[i].flags;
    if (fl & 4) {
        bt_glob.nconn--;
        bt_glob.buf.acl += bt_glob.conn[i].f1a;
    } else if (fl & 8)
        bt_glob.buf.sco += bt_glob.conn[i].f1a;
    while (q = &bt_glob.conn[i].q, q->next != q) {
        e.handle = bt_glob.conn[i].handle;
        e.type = 17;
        e.pkt = dl_removeHead(q);
        bt_coreNotify(3, (struct bt_coreEv *)&e);
    }
    bt_glob.conn[i].flags = 0;
    bt_glob.conn[i].f1a = 0;
    bt_glob.conn[i].fc = 0;
    bt_glob.conn[i].f14 = 0;
    bt_glob.conn[i].f10 = 0;
    return 0;
}
