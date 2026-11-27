/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char BSS_FBUS_OK[] __asm__("s_0837c0c4");
extern const char BSS_FBUS_ERROR_DEFAULT[] __asm__("s_0837bb98");
extern const char key_result[] __asm__("s_0837bb90");
extern const char msg_send_failed[] __asm__("s_0837c338");
extern const char msg_no_call[] __asm__("s_0837c378");

int fbus_handleConnected(struct bssfbus_inst *c, int **ev)
{
    int ret = 0;
    const char *value = BSS_FBUS_OK;

    if (c->calls[3] != 0) {
        if (ev[0] == 0 && *ev[1] == 0)
            ;
        else if (ev[0] == (int *)1 && *ev[1] == 0)
            ;
        else
            value = BSS_FBUS_ERROR_DEFAULT;
        if (fbus_sendGCFResp(c->module, c->calls[3], key_result, value) != 0) {
            ret = 1;
            fbus_SendError(c->module, msg_send_failed);
            GCFStruct_FreeGCFStruct(c->calls[3]);
        }
        c->calls[3] = 0;
    } else {
        fbus_SendError(c->module, msg_no_call);
    }
    return ret;
}
