/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

extern const char msg_resp_header_failed[] __asm__("s_08379200");
extern const char key_address[] __asm__("s_08379238");
extern const char BSS_OPP_ERROR_DEFAULT[] __asm__("s_08378ff8");
extern const char msg_parse_address[] __asm__("s_08379240");
extern const char BSS_OPP_OK[] __asm__("s_08379180");
extern const char key_result[] __asm__("s_08378ff0");
extern const char msg_append_failed[] __asm__("s_08379270");
extern const char msg_send_failed[] __asm__("s_083792a4");
extern const char opp_device[] __asm__("s_08379118");
extern const char msg_io_open_failed[] __asm__("s_083792e0");

int callOppRejectCb(struct bssopp *self, void *req)
{
    int ret = 0;
    void *resp = 0;
    const char *addr;
    const char *result;
    struct bssopp_io_config config;
    struct bssopp_msg msg;
    void *io;

    bss_lock();
    if (opp_CheckInstance(self, req) != 0) {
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
        if (GCFStruct_AppendIdentFV(resp, key_result, result) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_append_failed);
        } else if (CDispatcher_SendGCFStruct2Router(self->owner, resp) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_send_failed);
            GCFStruct_FreeGCFStruct(resp);
        } else {
            config.callback = OPP_callback;
            io = 0;
            config.ctx = io;
            io = _io_open(opp_device, &config);
            if (io == 0) {
                CDispatcher_SendError2Router(self->owner, msg_io_open_failed);
            } else {
                msg.type = 1;
                msg.addr = addr;
                _io_write(io, &msg, 0);
                _io_close(io);
            }
        }
    }
    resp = 0;
    bss_unlock();
    return ret;
}
