/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

struct BssHspgwIoMsg {
    int type;
    void *data;
    int len;
};

extern const char key_data[] __asm__("s_0836ee8c");
extern const char key_error[] __asm__("s_0836ee3c");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_0836ee58");

int GCFStruct_CreateRespHeader(void *gcf, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out, int *outLen)
    __asm__("FUN_08047a34");
int BssHspgw_GetHandle(struct BssHspgwInst *inst, void *gcf, int *out) __asm__("FUN_081b7d48");
int BssHspgw_GetCodec(struct BssHspgwInst *inst, void *gcf, const char **out) __asm__("FUN_081b7da0");
int io_write(void *io, struct BssHspgwIoMsg *msg, int flags) __asm__("FUN_081d80c0");

int BssHspgw_GCF_CB_Write(struct BssHspgwInst *inst, void *gcf) __asm__("FUN_081b82e0");

int BssHspgw_GCF_CB_Write(struct BssHspgwInst *inst, void *gcf)
{
    struct BssHspgwIoMsg msg;
    int ret = 0;
    void *resp = 0;
    int handle = 0;
    const char *codec = 0;
    const char *data = 0;
    int written = 0;
    int len;
    void *buf;
    struct BssHspgwConn *c;

    BSS_Lock();
    if (BssHspgw_CheckParams(inst, gcf) != 0)
        ret = 1;
    else if (BssHspgw_CheckInst(inst, gcf, 1) != 0)
        ret = 1;
    else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0)
        ret = 1;
    else if (BssHspgw_GetHandle(inst, gcf, &handle) == 0 && BssHspgw_GetCodec(inst, gcf, &codec) == 0
             && GCFStruct_GetString(gcf, key_data, &data) == 0) {
        c = &inst->conns[handle - 1];
        if (c->used != 0 && c->io != 0 && c->connected != 0 && c->f3c == 0 && c->entry[7] == 0
            && c->entry[0] == 0 && c->entry[1] == 0 && c->entry[2] == 0 && c->entry[3] == 0) {
            len = 0;
            c->f44 = (int)codec;
            if (StarRec_StrCodecMgrDecode(inst->codec, codec, data, StarRec_PAL_strlen(data), 0, &len) == 0
                && (buf = internStarRec_PAL_calloc(len, 1)) != 0) {
                if (StarRec_StrCodecMgrDecode(inst->codec, codec, data, StarRec_PAL_strlen(data), buf, &len) != 0)
                    internStarRec_PAL_free(buf);
                else {
                    c->entry[7] = resp;
                    msg.type = 6;
                    msg.data = buf;
                    msg.len = len;
                    if (io_write(c->io, &msg, 0) < 0) {
                        internStarRec_PAL_free(buf);
                        c->entry[7] = 0;
                    } else {
                        c->f3c = buf;
                        written = 1;
                    }
                }
            }
        }
    }
    if (resp != 0 && !written) {
        ret = BssHspgw_SendGCFResp(inst, resp, key_error, WRITE_ERROR_DEFAULT);
        resp = 0;
    }
    BSS_Unlock();
    return ret;
}
