/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

#define DL_INIT(h) do { struct dl *_h = (h); _h->next = _h; _h->prev = _h; } while (0)
#define DL_INIT2(h) do { struct dl *_h = (h); _h->prev = _h; _h->next = _h; } while (0)

void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
void bt_muxTimeout(struct bt_timer *t) __asm__("FUN_081f7dc0");

int bt_muxAlloc(struct bt_muxL2 *l2, unsigned short cid, unsigned char *pm) __asm__("FUN_081f70e0");

int bt_muxAlloc(struct bt_muxL2 *l2, unsigned short cid, unsigned char *pm)
{
    int ret = 1;
    unsigned int m = 0;
    unsigned int i;
    unsigned char *p;

    for (i = 7; i != 0; i--) {
        if (bt_glob.mux[i - 1].flags & 2) {
            if (l2 == bt_glob.mux[i - 1].f110) {
                m = i - 1;
                ret = 5;
                break;
            }
        } else {
            m = i - 1;
            ret = 0;
        }
    }
    if (ret == 0) {
        p = bt_glob.mux[m].bufData[0];
        DL_INIT2(&bt_glob.mux[m].txFree);
        for (i = 0; i <= 18; i++) {
            bt_glob.mux[m].bufs[i].buf = p;
            p += 11;
            dl_append(&bt_glob.mux[m].txFree, &bt_glob.mux[m].bufs[i].dl);
        }
        bt_glob.mux[m].tx.buf = bt_glob.mux[m].txData;
        DL_INIT(&bt_glob.mux[m].rxPend);
        bt_glob.mux[m].f110 = l2;
        bt_glob.mux[m].cid = cid;
        bt_glob.mux[m].flags = 2;
        bt_glob.mux[m].f123 = 0;
        bt_glob.mux[m].tmr[0].cb = bt_muxTimeout;
        bt_glob.mux[m].tmr[0].owner = (void *)(m << 8 | 0xff);
        bt_glob.mux[m].f13c = 0;
        DL_INIT2(&bt_glob.mux[m].dlcList);
    }
    *pm = m;
    return ret;
}

