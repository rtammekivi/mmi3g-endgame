/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

int MuxChan_Create(struct Mux *mux, unsigned int idx, unsigned int rxsize, unsigned int txsize,
                   unsigned int maxlen, struct MuxChan **out) __asm__("FUN_0815d8bc");

int MuxChan_Create(struct Mux *mux, unsigned int idx, unsigned int rxsize, unsigned int txsize,
                   unsigned int maxlen, struct MuxChan **out)
{
    int ret = 0;
    struct MuxChan *c;

    if (idx > 4 || mux->chan[idx] != 0) {
        ret = 1;
    } else {
        c = internStarRec_PAL_malloc(sizeof(struct MuxChan));
        if (c == 0) {
            ret = 5;
        } else {
            StarRec_PAL_memset(c, 0, sizeof(struct MuxChan));
            c->txbufs.prev = (struct MuxBuf *)&c->txbufs;
            c->txbufs.next = (struct MuxBuf *)&c->txbufs;
            c->mux = mux;
            c->rxbufs.prev = (struct MuxBuf *)&c->rxbufs;
            c->rxbufs.next = (struct MuxBuf *)&c->rxbufs;
            if (MuxRing_Alloc(&c->tx, txsize) != 1 || MuxRing_Alloc(&c->rx, rxsize) != 1)
                ret = 5;
            if (ret != 0) {
                MuxChan_Destroy(&c);
                *out = 0;
            } else {
                *out = c;
                mux->chan[idx] = c;
                MuxChan_Init(c, maxlen);
            }
        }
    }
    return ret;
}
