/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

struct BssHspgwIoMsg {
    int type;
    int f04;
    int f08;
};

extern const char key_data[] __asm__("s_0836ee8c");
extern const char s_empty[] __asm__("d_0836eebc");
extern const char key_error[] __asm__("s_0836ee3c");
extern const char READ_ERROR_NONE[] __asm__("s_0836ee94");
extern const char READ_ERROR_DATA_LEAK[] __asm__("s_0836eea4");
extern const char READ_ERROR_DEFAULT[] __asm__("s_0836ee44");

int StarRec_StrCodecMgrEncode(void *mgr, int codec, const void *data, int len, char *out, int *outLen)
    __asm__("FUN_08049244");
int io_write(void *io, struct BssHspgwIoMsg *msg, int flags) __asm__("FUN_081d80c0");

int BssHspgw_IoRead(struct BssHspgwConn *c) __asm__("FUN_081b84ec");

int BssHspgw_IoRead(struct BssHspgwConn *c)
{
    int status[3];
    struct BssHspgwIoMsg msg;
    struct BssHspgwQMsg *q;
    int len;
    int ret = 0;
    struct BssHspgwInst *inst = c->module;
    void *resp = c->entry[6];
    const char *err = READ_ERROR_DEFAULT;
    int pending;
    char *buf = 0;
    int ok;

    q = 0;
    len = 0;
    pending = 0;
    if (resp == 0)
        ret = 1;
    else if (MsgQueue_GetStatus(c->queue, status) == 0) {
        if (status[0] == 0) {
            if (c->connected == 1)
                pending = 1;
            else
                err = READ_ERROR_NONE;
        } else if (MsgQueue_ReceiveMsg(c->queue, &q) == 0) {
            if (status[0] + 2 < status[2] && c->f48 == 0 && c->connected == 1) {
                msg.type = 7;
                ok = io_write(c->io, &msg, 0) >= 0;
                if (ok)
                    c->f48 = 1;
            }
            if (q != 0) {
                int codec = c->f40;

                if (StarRec_StrCodecMgrEncode(inst->codec, codec, q->data, q->len, 0, &len) == 0
                    && (buf = internStarRec_PAL_calloc(len, 1)) != 0) {
                    if (StarRec_StrCodecMgrEncode(inst->codec, codec, q->data, q->len, buf, &len) != 0) {
                        internStarRec_PAL_free(buf);
                        buf = 0;
                    } else {
                        if (len - 1 != StarRec_PAL_strlen(buf))
                            err = READ_ERROR_DATA_LEAK;
                        else
                            err = READ_ERROR_NONE;
                    }
                }
                internStarRec_PAL_free(q->data);
                q->data = 0;
                q->len = 0;
                internStarRec_PAL_free(q);
                q = 0;
            }
        }
    }
    if (resp != 0 && !pending) {
        if (buf != 0) {
            GCFStruct_AppendStringFV(resp, key_data, buf);
            internStarRec_PAL_free(buf);
        } else
            GCFStruct_AppendStringFV(resp, key_data, s_empty);
        ret = BssHspgw_SendGCFResp(inst, resp, key_error, err);
        resp = 0;
        c->entry[6] = resp;
    }
    return ret;
}
