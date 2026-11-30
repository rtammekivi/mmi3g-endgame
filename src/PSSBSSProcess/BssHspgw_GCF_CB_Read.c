/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

extern const char key_data[] __asm__("s_0836ee8c");
extern const char s_empty[] __asm__("d_0836eebc");
extern const char key_error[] __asm__("s_0836ee3c");
extern const char READ_ERROR_DEFAULT[] __asm__("s_0836ee44");

int GCFStruct_CreateRespHeader(void *gcf, void **resp) __asm__("FUN_080489a0");
int BssHspgw_GetHandle(struct BssHspgwInst *inst, void *gcf, int *out) __asm__("FUN_081b7d48");
int BssHspgw_GetCodec(struct BssHspgwInst *inst, void *gcf, const char **out) __asm__("FUN_081b7da0");
int BssHspgw_IoRead(struct BssHspgwConn *c) __asm__("FUN_081b84ec");

int BssHspgw_GCF_CB_Read(struct BssHspgwInst *inst, void *gcf) __asm__("FUN_081b86b8");

int BssHspgw_GCF_CB_Read(struct BssHspgwInst *inst, void *gcf)
{
    int ret = 0;
    int written = 0;
    void *resp = 0;
    int handle = 0;
    const char *codec = 0;
    struct BssHspgwConn *c;

    BSS_Lock();
    if (BssHspgw_CheckParams(inst, gcf) != 0)
        ret = 1;
    else if (BssHspgw_CheckInst(inst, gcf, 1) != 0)
        ret = 1;
    else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0)
        ret = 1;
    else if (BssHspgw_GetHandle(inst, gcf, &handle) == 0 && BssHspgw_GetCodec(inst, gcf, &codec) == 0) {
        c = &inst->conns[handle - 1];
        if (c->used != 0 && c->io != 0 && c->connected != 0 && c->entry[6] == 0 && c->entry[0] == 0
            && c->entry[1] == 0 && c->entry[2] == 0 && c->entry[3] == 0) {
            c->f40 = (int)codec;
            c->entry[6] = resp;
            ret = BssHspgw_IoRead(c);
            if (ret == 0)
                written = 1;
            resp = 0;
        }
    }
    if (resp != 0 && !written) {
        GCFStruct_AppendStringFV(resp, key_data, s_empty);
        ret = BssHspgw_SendGCFResp(inst, resp, key_error, READ_ERROR_DEFAULT);
        resp = 0;
    }
    BSS_Unlock();
    return ret;
}
