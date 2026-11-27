/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_invalid_parameter[] __asm__("s_08383b84");
extern const char msg_append_ident[] __asm__("s_08383bac");
extern const char msg_send_failed[] __asm__("s_08383be4");

int sap_sendGCFResp(struct sap_module *m, void *resp, const char *ident, const char *value) __asm__("FUN_081d28d4");

int sap_sendGCFResp(struct sap_module *m, void *resp, const char *ident, const char *value)
{
    int ret = 0;

    if (m == 0) {
        ret = 1;
    } else if (resp == 0 || ident == 0 || value == 0) {
        sap_trace(3, m, msg_invalid_parameter);
        ret = 1;
    } else {
        if (GCFStruct_AppendIdentFV(resp, ident, value) != 0) {
            sap_trace(3, m, msg_append_ident);
            ret = 1;
        }
        if (CDispatcher_SendGCFStruct2Router(m->owner, resp) != 0) {
            sap_trace(3, m, msg_send_failed);
            ret = 1;
        }
    }
    if (ret != 0)
        GCFStruct_FreeGCFStruct(resp);
    return ret;
}
