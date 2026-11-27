/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char BSS_FBUS_Read[] __asm__("s_0837b78c");
extern const char key_error[] __asm__("s_0837bb60");
extern const char READ_ERROR_DEFAULT[] __asm__("s_0837bb68");
extern const char BSS_FBUS_Write[] __asm__("s_0837b828");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_0837bb7c");
extern const char key_result[] __asm__("s_0837bb90");
extern const char BSS_FBUS_ERROR_DEFAULT[] __asm__("s_0837bb98");

static inline void fbus_freeInstance(struct bssfbus_inst *inst)
{
    unsigned k;
    struct gcf_header *resp;
    const char *ident;
    const char *value;

    if (inst == 0)
        return;
    for (k = 0; k < 8; k++) {
        if (inst->calls[k] != 0) {
            resp = inst->calls[k];
            ident = 0;
            value = 0;
            if (resp->src_addr != 0 && *resp->src_addr != 0) {
                if (StarRec_PAL_strcmp(*resp->src_addr, BSS_FBUS_Read) == 0) {
                    ident = key_error;
                    value = READ_ERROR_DEFAULT;
                } else if (StarRec_PAL_strcmp(*resp->src_addr, BSS_FBUS_Write) == 0) {
                    ident = key_error;
                    value = WRITE_ERROR_DEFAULT;
                } else {
                    ident = key_result;
                    value = BSS_FBUS_ERROR_DEFAULT;
                }
            }
            if (fbus_sendGCFResp(inst->module, resp, ident, value) != 0)
                GCFStruct_FreeGCFStruct(resp);
            inst->calls[k] = 0;
        }
    }
    if (inst->io != 0) {
        _io_close(inst->io);
        inst->io = 0;
    }
    if (inst->queue != 0) {
        int status[3];
        struct bssfbus_qmsg *msg;

        for (MsgQueue_GetStatus(inst->queue, status); status[0] != 0; MsgQueue_GetStatus(inst->queue, status)) {
            MsgQueue_ReceiveMsg(inst->queue, &msg);
            internStarRec_PAL_free(msg->data);
            msg->data = 0;
            msg->len = 0;
            internStarRec_PAL_free(msg);
            msg = 0;
        }
        MsgQueue_DeInit(&inst->queue);
        inst->reading = 0;
    }
    inst->id = 0;
    inst->module = 0;
    inst->used = 0;
    inst->connected = 0;
}

int FBUS_DeInit(struct bssfbus **pm) __asm__("FUN_081c941c");

int FBUS_DeInit(struct bssfbus **pm)
{
    int ret = 0;
    struct bssfbus *m;
    unsigned i;

    if (pm == 0)
        return 1;
    m = *pm;
    if (m == 0) {
        ret = 1;
    } else {
        if (m->instances != 0) {
            for (i = 0; i < m->count; i++)
                fbus_freeInstance(&m->instances[i]);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
        }
        StarRec_StrCodecMgrDeInit(&m->codec);
        internStarRec_PAL_free(m);
        m = 0;
        *pm = m;
    }
    return ret;
}
