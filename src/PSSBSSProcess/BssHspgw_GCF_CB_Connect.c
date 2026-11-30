/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

struct BssHspgwIoMsg {
    int type;
    void *data;
    int f08;
};

extern const char key_handle[] __asm__("s_0836ed24");
extern const char key_result[] __asm__("s_0836ee6c");
extern const char key_address[] __asm__("s_0836eec0");
extern const char ERROR_DEFAULT[] __asm__("s_0836ee74");
extern const char ERROR_NO_FREE_INSTANCE[] __asm__("s_0836eec8");

int GCFStruct_CreateRespHeader(void *gcf, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int BssHspgw_ConnAlloc(struct BssHspgwInst *inst, struct BssHspgwConn **out) __asm__("FUN_081b7b94");
int BssHspgw_GetEntryName(struct BssHspgwInst *inst, void *gcf, char **out) __asm__("FUN_081b7ce0");
void *BssHspgw_IoOpen(struct BssHspgwConn *c) __asm__("FUN_081b7e98");
int io_write(void *io, struct BssHspgwIoMsg *msg, int flags) __asm__("FUN_081d80c0");

int BssHspgw_GCF_CB_Connect(struct BssHspgwInst *inst, void *gcf) __asm__("FUN_081b8b84");

int BssHspgw_GCF_CB_Connect(struct BssHspgwInst *inst, void *gcf)
{
    struct BssHspgwIoMsg msg;
    int ret = 0;
    int written = 0;
    void *resp = 0;
    const char *addr = 0;
    const char *err = ERROR_DEFAULT;
    struct BssHspgwConn *c;
    int ok;

    BSS_Lock();
    if (BssHspgw_CheckParams(inst, gcf) != 0)
        ret = 1;
    else if (BssHspgw_CheckInst(inst, gcf, 1) != 0)
        ret = 1;
    else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0)
        ret = 1;
    else if (GCFStruct_GetString(gcf, key_address, &addr) == 0) {
        c = 0;
        if (BssHspgw_ConnAlloc(inst, &c) == 0)
            err = ERROR_NO_FREE_INSTANCE;
        else if (BssHspgw_GetEntryName(inst, gcf, &c->dest) != 0)
            c->used = 0;
        else {
            c->io = BssHspgw_IoOpen(c);
            if (c->io == 0) {
                internStarRec_PAL_free(c->dest);
                c->dest = 0;
                BssHspgw_ConnReset(c);
            } else {
                c->entry[0] = resp;
                msg.type = 2;
                msg.data = (void *)addr;
                ok = io_write(c->io, &msg, 0) >= 0;
                if (!ok) {
                    io_close(c->io);
                    internStarRec_PAL_free(c->dest);
                    c->dest = 0;
                    BssHspgw_ConnReset(c);
                } else
                    written = 1;
            }
        }
    }
    if (resp != 0 && !written) {
        GCFStruct_AppendIntFV(resp, key_handle, 0);
        ret = BssHspgw_SendGCFResp(inst, resp, key_result, err);
        resp = 0;
    }
    BSS_Unlock();
    return ret;
}
