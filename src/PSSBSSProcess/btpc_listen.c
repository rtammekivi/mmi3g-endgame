/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

int btpc_listen(struct btpc *p) __asm__("FUN_0820d8c4");

int btpc_listen(struct btpc *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (p->state != 0 || btport_listen(p->port, &btpc_flag) != 0)
        ret = 5;
    else {
        if (++btpc_refs == 1) {
            btpc_sdpRec.nattr = 3;
            btpc_sdpRec.attrs = btpc_sdpAttrs;
            btpc_sdpRec.f10 = 0;
            {
                register unsigned char c __asm__("r3") = btpc_flag;
                btpc_sdpChannel = c;
            }
            if (sppch_sdpAdd(&btpc_sdpRec) != 0)
                ret = 5;
        }
        p->state = 1;
    }
    return ret;
}
