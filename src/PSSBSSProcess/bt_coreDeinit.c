/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btcore.h"
#include "byteorder.h"

struct bt_coreDeinitEv {
    int status;
    unsigned short handle;
    void *p;
};

struct bt_coreDeinitPkt {
    struct dl dl;
    unsigned short len;
    unsigned char *data;
    unsigned char type;
};

extern struct dl bt_coreListE __asm__("d_083d8ec4");
extern unsigned short bt_coreMode __asm__("d_083d8f58");

void bt_hciEventIn(struct bt_coreDeinitPkt *p) __asm__("FUN_081ea838");

void bt_coreDeinit(void)
{
    struct bt_coreDeinitEv ev;
    struct bt_coreDeinitPkt pkt;
    unsigned char buf[8];
    unsigned int i;
    struct dl *m;

    bt_coreState = 2;
    buf[0] = 5;
    buf[1] = 4;
    buf[2] = 0;
    buf[5] = 22;
    pkt.type = 2;
    pkt.data = buf;
    pkt.len = 6;
    for (i = 0; i < 10; i = (unsigned short)(i + 1)) {
        struct dl *q;
        if (!(bt_glob.conn[i].flags & 1))
            continue;
        while ((q = &bt_glob.conn[i].q)->next != q) {
            ev.p = dl_removeHead(q);
            ev.handle = bt_glob.conn[i].handle;
            ev.status = 17;
            bt_coreNotify(3, (struct bt_coreEv *)&ev);
        }
    }
    for (i = 0; i < 10; i = (unsigned short)(i + 1)) {
        if ((bt_glob.conn[i].flags & 1) && (bt_glob.conn[i].flags & 8)) {
            le16_put(buf + 3, bt_glob.conn[i].handle);
            bt_hciEventIn(&pkt);
        }
    }
    for (i = 0; i < 10; i = (unsigned short)(i + 1)) {
        if ((bt_glob.conn[i].flags & 1) && !(bt_glob.conn[i].handle & 0xc000) && (bt_glob.conn[i].flags & 4)) {
            le16_put(buf + 3, bt_glob.conn[i].handle);
            bt_hciEventIn(&pkt);
        }
    }
    while (bt_coreListE.next != &bt_coreListE) {
        m = dl_removeHead(&bt_coreListE);
        if (m != &bt_coreCmd.dl) {
            ev.status = 17;
            ev.p = m;
            bt_coreNotify(4, (struct bt_coreEv *)&ev);
        }
    }
    while (bt_corePendQ.next != &bt_corePendQ) {
        m = dl_removeHead(&bt_corePendQ);
        ev.status = 17;
        ev.p = m;
        bt_coreNotify(4, (struct bt_coreEv *)&ev);
    }
    while (bt_coreTxQ.next != &bt_coreTxQ) {
        m = dl_removeHead(&bt_coreTxQ);
        if (m != &bt_coreCmd.dl) {
            ev.status = 17;
            ev.p = m;
            bt_coreNotify(4, (struct bt_coreEv *)&ev);
        }
    }
    bt_coreListA.next = &bt_coreListA;
    bt_coreListA.prev = &bt_coreListA;
    bt_coreMode = 2;
    bt_coreUp = 1;
}
