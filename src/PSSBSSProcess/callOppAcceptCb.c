/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

extern const char msg_resp_header_failed[] __asm__("s_08379524");
extern const char key_address[] __asm__("s_08379238");
extern const char BSS_OPP_ERROR_DEFAULT[] __asm__("s_08378ff8");
extern const char msg_parse_address[] __asm__("s_0837955c");
extern const char BSS_OPP_OK[] __asm__("s_08379180");
extern const char key_handle[] __asm__("s_0837918c");
extern const char key_result[] __asm__("s_08378ff0");
extern const char msg_append_failed[] __asm__("s_0837958c");
extern const char msg_send_failed[] __asm__("s_083795c0");

static inline void opp_io_accept(struct bssopp_inst *inst, struct bssopp_msg *msg, const char *addr)
{
    msg->addr = addr;
    _io_write(inst->io, msg, 0);
}

int callOppAcceptCb(struct bssopp *self, void *req)
{
    int ret = 0;
    void *resp = 0;
    int *handle = 0;
    const char *addr;
    const char *result;
    struct bssopp_msg msg;

    bss_lock();
    if (opp_CheckInstance(self, req) != 0 || opp_checkGcfHeaderContent(req, self, &handle) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_resp_header_failed);
    } else {
        addr = 0;
        result = BSS_OPP_ERROR_DEFAULT;
        if (GCFStruct_GetString(req, key_address, &addr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_parse_address);
        }
        if (ret == 0)
            result = BSS_OPP_OK;
        if (GCFStruct_AppendIntFV(resp, key_handle, *handle) != 0 || GCFStruct_AppendIdentFV(resp, key_result, result) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_append_failed);
        } else if (CDispatcher_SendGCFStruct2Router(self->owner, resp) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_send_failed);
            GCFStruct_FreeGCFStruct(resp);
        } else {
            msg.type = 0;
            opp_io_accept(&self->instances[*handle - 1], &msg, addr);
        }
    }
    resp = 0;
    bss_unlock();
    return ret;
}
