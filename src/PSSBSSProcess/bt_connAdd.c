/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern unsigned short bt_coreCfgA __asm__("d_083d918c");

unsigned short bt_connFind(unsigned short h) __asm__("FUN_081eb864");
void bt_connNewHandle(unsigned short *h) __asm__("FUN_081eb8c4");

unsigned short bt_connAdd(unsigned short h, unsigned char type) __asm__("FUN_081eb924");

unsigned short bt_connAdd(unsigned short h, unsigned char type)
{
    struct bt_glob *g = &bt_glob;
    unsigned short *p = &bt_coreCfgA;
    unsigned short i;
    struct dl *q;

    if (*p == h || *(p = &g->cfgB) == h) {
        i = bt_connFind(h);
        if (i != 0xffff) {
            bt_connNewHandle(p);
            __asm__ volatile ("" : : "r" (g));
            g->conn[i].handle = *p;
        }
    }
    if (bt_connFind(h) == 0xffff) {
        for (i = 0; i < 10; i++) {
            if (!(bt_glob.conn[i].flags & 1)) {
                bt_glob.conn[i].handle = h;
                q = &bt_glob.conn[i].q;
                q->prev = q;
                q->next = q;
                bt_glob.conn[i].flags = 1;
                if (type == 1) {
                    bt_glob.nconn++;
                    bt_glob.conn[i].flags |= 4;
                } else if (type == 0 || type == 2)
                    bt_glob.conn[i].flags |= 8;
                return i;
            }
        }
    }
    return 0xffff;
}
