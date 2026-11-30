/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

extern const char key_handle[] __asm__("s_0836ed24");
extern const char key_result[] __asm__("s_0836ee6c");
extern const char ERROR_DEFAULT[] __asm__("s_0836ee74");

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int BssHspgw_IoWrite(struct BssHspgwConn *c) __asm__("FUN_081b7e6c");

int BssHspgw_TimeoutConnect(struct BssHspgwInst *inst, void *gcf) __asm__("FUN_081b9260");

int BssHspgw_TimeoutConnect(struct BssHspgwInst *inst, void *gcf)
{
    int ret = 0;
    struct BssHspgwEntry *e = 0;
    int written = 0;
    int timeout = 0;
    struct BssHspgwConn *c = 0;

    BSS_Lock();
    if (BssHspgw_CheckParams(inst, gcf) != 0 || BssHspgw_CheckInst(inst, gcf, 3) != 0
        || BssHspgw_FindConn(inst, (struct BssHspgwEntry *)gcf, 0, &c) != 0)
        ret = 1;
    else {
        e = c->entry[0];
        if (BssHspgw_IoWrite(c) != 0)
            written = 1;
    }
    if (e != 0 && !written && timeout == 1) {
        GCFStruct_AppendIntFV(e, key_handle, 0);
        ret = BssHspgw_RespondCall(c, 0, key_result, ERROR_DEFAULT);
        e = 0;
        c->entry[0] = e;
        io_close(c->io);
        internStarRec_PAL_free(c->dest);
        c->dest = 0;
        BssHspgw_ConnReset(c);
    }
    BSS_Unlock();
    return ret;
}
