/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"
#include "byteorder.h"

int bt_coreQueue(unsigned short op, unsigned char f, struct bt_coreMsg *m, int now)
{
    int ret = 2;
    unsigned char st;

    if (m == 0)
        return 18;
    le16_put(m->op, op);
    m->f10 = f;
    st = bt_coreState;
    if (st == 1 && now == 0)
        dl_insertTail(&bt_corePendQ, &m->dl);
    else if (st == 4 || now != 0) {
        dl_insertTail(&bt_coreTxQ, &m->dl);
        bt_coreKick();
    } else
        ret = 1;
    return ret;
}
