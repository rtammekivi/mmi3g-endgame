/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

void bt_scanQueue(int which) __asm__("FUN_081eda2c");

void bt_scanQueue(int which)
{
    unsigned short par[4];
    struct bt_scanReq *r;
    unsigned char v;
    int mode;

    par[0] = 0;
    par[1] = 0;
    par[2] = 0;
    par[3] = 0;
    if (which == 1) {
        r = &bt_glob.scanA;
        {
            struct bt_glob *g = &bt_glob;

            if (g->f50 & 4) {
                if (dl_contains(&g->hq[1], &bt_glob.scanNew.dl)) {
                    memcpy(g->key[1].data, g->scanNew.data, 8);
                    g->key[1].valid = g->scanNew.valid;
                    dl_unlink(&bt_glob.scanNew.dl);
                    g->f50 &= ~4;
                }
            }
        }
        if (dl_contains(&bt_glob.hq[1], &bt_glob.scanB.dl))
            dl_unlink(&bt_glob.scanB.dl);
        {
            struct bt_glob *g = &bt_glob;

            v = g->key[2].valid;
            memcpy(par, g->key[2].data, 8);
        }
        mode = 0;
    } else {
        r = &bt_glob.scanB;
        {
            struct bt_glob *g = &bt_glob;

            if (g->f50 & 4) {
                if (dl_contains(&g->hq[1], &bt_glob.scanNew.dl)) {
                    memcpy(g->key[2].data, g->scanNew.data, 8);
                    g->key[2].valid = g->scanNew.valid;
                    dl_unlink(&bt_glob.scanNew.dl);
                    g->f50 &= ~4;
                }
            }
        }
        if (dl_contains(&bt_glob.hq[1], &bt_glob.scanA.dl))
            dl_unlink(&bt_glob.scanA.dl);
        {
            struct bt_glob *g = &bt_glob;

            v = g->key[1].valid;
            memcpy(par, g->key[1].data, 8);
        }
        mode = 1;
    }
    bt_glob.f50 |= 8;
    r->mode = mode;
    memcpy(r->data, par, 8);
    r->valid = v;
    dl_insertHead(&bt_glob.hq[1], &r->dl);
}
