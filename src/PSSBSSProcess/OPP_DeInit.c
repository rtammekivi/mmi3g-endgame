/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

extern const char key_result[] __asm__("s_08378ff0");
extern const char BSS_OPP_ERROR_DEFAULT[] __asm__("s_08378ff8");
extern const char msg_append_failed[] __asm__("s_08379010");
extern const char msg_send_failed[] __asm__("s_08379048");

struct bssopp_qmsg {
    void *data;
    int len;
};

int MsgQueue_GetStatus(void *queue, int *status) __asm__("FUN_08048428");
int MsgQueue_ReceiveMsg(void *queue, struct bssopp_qmsg **msg) __asm__("FUN_08047adc");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");

int OPP_DeInit(struct bssopp **pm) __asm__("FUN_081c4ff0");

int OPP_DeInit(struct bssopp **pm)
{
    int ret = 0;
    struct bssopp *m;
    unsigned i;

    if (pm == 0)
        return 1;
    m = *pm;
    if (m == 0) {
        ret = 1;
    } else {
        if (m->instances != 0) {
            for (i = 0; i < m->count; i++) {
                struct bssopp_inst *inst = &m->instances[i];
                unsigned k;

                for (k = 0; k < 5; k++) {
                    if (inst->calls[k] != 0) {
                        if (GCFStruct_AppendIdentFV(inst->calls[k], key_result, BSS_OPP_ERROR_DEFAULT) != 0)
                            CDispatcher_SendError2Router(inst->module->owner, msg_append_failed);
                        if (CDispatcher_SendGCFStruct2Router(inst->module->owner, inst->calls[k]) != 0) {
                            CDispatcher_SendError2Router(inst->module->owner, msg_send_failed);
                            GCFStruct_FreeGCFStruct(inst->calls[k]);
                        }
                        inst->calls[k] = 0;
                    }
                }
                if (inst->io != 0) {
                    _io_close(inst->io);
                    inst->io = 0;
                }
                if (inst->queue != 0) {
                    int status[3];
                    struct bssopp_qmsg *msg;

                    for (MsgQueue_GetStatus(inst->queue, status); status[0] != 0;
                         MsgQueue_GetStatus(inst->queue, status)) {
                        MsgQueue_ReceiveMsg(inst->queue, &msg);
                        internStarRec_PAL_free(msg->data);
                        msg->data = 0;
                        msg->len = 0;
                        internStarRec_PAL_free(msg);
                        msg = 0;
                    }
                    MsgQueue_DeInit(&inst->queue);
                    inst->pending = 0;
                }
                inst->id = 0;
                inst->state = 0;
                inst->module = 0;
            }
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
