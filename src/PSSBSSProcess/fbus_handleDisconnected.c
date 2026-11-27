/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char BSS_FBUS_OK[] __asm__("s_0837c0c4");
extern const char key_result[] __asm__("s_0837bb90");
extern const char msg_send_failed[] __asm__("s_0837c3ac");
extern const char BSS_FBUS_ERROR_LINK_DISCONNECTED[] __asm__("s_0837c3f4");
extern const char BSS_FBUS_DISCONNECTED[] __asm__("s_0837c418");
extern const char msg_create_failed[] __asm__("s_0837c430");
extern const char key_handle[] __asm__("s_0837ba40");
extern const char msg_append_failed[] __asm__("s_0837c468");
extern const char key_status[] __asm__("s_0837c4b4");

int fbus_handleDisconnected(struct bssfbus_inst *c, int **ev)
{
    const char *value = BSS_FBUS_OK;
    int ret = 0;
    void *evt;

    if (c->calls[4] != 0) {
        if (fbus_sendGCFResp(c->module, c->calls[4], key_result, value) != 0) {
            ret = 1;
            fbus_SendError(c->module, msg_send_failed);
            GCFStruct_FreeGCFStruct(c->calls[4]);
        }
        c->calls[4] = 0;
    } else {
        evt = 0;
        if (ev[0] == 0 && *ev[1] == 1)
            value = BSS_FBUS_ERROR_LINK_DISCONNECTED;
        else if (ev[0] == (int *)1 && *ev[1] == 1)
            value = BSS_FBUS_ERROR_LINK_DISCONNECTED;
        else
            value = BSS_FBUS_OK;
        if (GCFStruct_CreateEvnt(c->dest, BSS_FBUS_DISCONNECTED, &evt) != 0) {
            fbus_SendError(c->module, msg_create_failed);
            ret = 1;
        } else {
            if (GCFStruct_AppendIntFV(evt, key_handle, c->id) != 0) {
                ret = 1;
                fbus_SendError(c->module, msg_append_failed);
            }
            if (fbus_sendGCFResp(c->module, evt, key_status, value) != 0) {
                GCFStruct_FreeGCFStruct(evt);
                ret = 1;
            }
        }
        evt = 0;
    }
    return ret;
}
