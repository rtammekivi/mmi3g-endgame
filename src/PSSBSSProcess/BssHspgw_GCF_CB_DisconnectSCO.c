/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

struct BssHspgwIoMsg {
    int type;
    int f04;
    int f08;
};

extern const char key_result[] __asm__("s_0836ee6c");
extern const char ERROR_DEFAULT[] __asm__("s_0836ee74");

int GCFStruct_CreateRespHeader(void *gcf, void **resp) __asm__("FUN_080489a0");
int BssHspgw_GetHandle(struct BssHspgwInst *inst, void *gcf, int *out) __asm__("FUN_081b7d48");
int io_write(void *io, struct BssHspgwIoMsg *msg, int flags) __asm__("FUN_081d80c0");

int BssHspgw_GCF_CB_DisconnectSCO(struct BssHspgwInst *inst, void *gcf) __asm__("FUN_081b8800");

int BssHspgw_GCF_CB_DisconnectSCO(struct BssHspgwInst *inst, void *gcf)
{
    struct BssHspgwIoMsg msg;
    int ret = 0;
    int written = 0;
    void *resp = 0;
    int handle = 0;
    struct BssHspgwConn *c;
    int ok;

    BSS_Lock();
    if (BssHspgw_CheckParams(inst, gcf) != 0)
        ret = 1;
    else if (BssHspgw_CheckInst(inst, gcf, 1) != 0)
        ret = 1;
    else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0)
        ret = 1;
    else if (BssHspgw_GetHandle(inst, gcf, &handle) == 0) {
        c = &inst->conns[handle - 1];
        if (c->used != 0 && c->io != 0 && c->connected != 0 && c->entry[5] == 0 && c->entry[0] == 0
            && c->entry[1] == 0 && c->entry[2] == 0 && c->entry[3] == 0 && c->entry[4] == 0) {
            c->entry[5] = resp;
            msg.type = 5;
            ok = io_write(c->io, &msg, 0) >= 0;
            if (ok == 0)
                c->entry[5] = 0;
            else
                written = 1;
        }
    }
    if (resp != 0 && !written) {
        ret = BssHspgw_SendGCFResp(inst, resp, key_result, ERROR_DEFAULT);
        resp = 0;
    }
    BSS_Unlock();
    return ret;
}
