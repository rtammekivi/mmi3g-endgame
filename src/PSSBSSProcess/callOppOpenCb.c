/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

extern const char msg_resp_header_failed[] __asm__("s_08379088");
extern const char BSS_OPP_ERROR_DEFAULT[] __asm__("s_08378ff8");
extern const char msg_no_free_instance[] __asm__("s_083790bc");
extern const char msg_reset_failed[] __asm__("s_083790f0");
extern const char opp_device[] __asm__("s_08379118");
extern const char msg_open_failed[] __asm__("s_08379128");
extern const char msg_calloc_failed[] __asm__("s_0837914c");
extern const char BSS_OPP_OK[] __asm__("s_08379180");
extern const char key_handle[] __asm__("s_0837918c");
extern const char key_result[] __asm__("s_08378ff0");
extern const char msg_append_failed[] __asm__("s_08379194");
extern const char msg_send_failed[] __asm__("s_083791c4");

int callOppOpenCb(struct bssopp *self, void *req) __asm__("FUN_081c5160");

int callOppOpenCb(struct bssopp *self, void *req)
{
    struct bssopp_inst *inst = 0;
    void *resp = 0;
    int ret = 1;
    unsigned i;
    unsigned id;
    const char *result;
    const char *addr;
    int len;
    struct bssopp_io_config config;

    bss_lock();
    if (self == 0) {
        bss_unlock();
        return 1;
    }
    if (req == 0) {
        bss_unlock();
        return 1;
    }
    if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_resp_header_failed);
    } else {
        result = BSS_OPP_ERROR_DEFAULT;
        for (i = 0; self->count > i + 1 && self->instances[i].state != 0; i++)
            ;
        id = i + 1;
        if (self->instances[id - 1].state != 0) {
            CDispatcher_SendInfo2Router(self->owner, msg_no_free_instance);
        } else {
            struct bssopp_inst *p = &self->instances[id - 1];
            p->state = 1;
            inst = p;
            __asm__ ("" : "+r"(inst), "+r"(p));
            config.ctx = p;
            inst->id = id;
            config.callback = OPP_callback;
            if (MsgQueue_Reset(p->queue) != 0)
                CDispatcher_SendError2Router(self->owner, msg_reset_failed);
            inst->io = _io_open(opp_device, &config);
            if (inst->io == 0) {
                CDispatcher_SendError2Router(self->owner, msg_open_failed);
            } else {
                addr = *((struct gcf_header *)req)->src_addr;
                len = StarRec_PAL_strlen(addr);
                inst->dest = internStarRec_PAL_calloc(len + 1, 1);
                if (inst->dest == 0) {
                    CDispatcher_SendError2Router(self->owner, msg_calloc_failed);
                } else {
                    StarRec_PAL_strncpy(inst->dest, addr, len);
                    __asm__ ("" : : "r"(inst)); __asm__ ("" : : "r"(inst)); 
                    result = BSS_OPP_OK;
                }
            }
        }
        if (GCFStruct_AppendIntFV(resp, key_handle, id) != 0 || GCFStruct_AppendIdentFV(resp, key_result, result) != 0)
            CDispatcher_SendError2Router(self->owner, msg_append_failed);
        else
            ret = 0;
        if (CDispatcher_SendGCFStruct2Router(self->owner, resp) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_send_failed);
            GCFStruct_FreeGCFStruct(resp);
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
