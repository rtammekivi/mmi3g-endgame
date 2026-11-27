/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

int oppclient_sendGCFResp(struct oppclient_module *m, void *resp, const char *ident, const char *value)
{
    int ret = 0;

    if (m == 0) {
        ret = 1;
    } else if (resp == 0 || ident == 0 || value == 0) {
        ret = 1;
    } else {
        if (GCFStruct_AppendIdentFV(resp, ident, value) != 0)
            ret = 1;
        if (CDispatcher_SendGCFStruct2Router(m->owner, resp) != 0)
            ret = 1;
    }
    if (ret != 0)
        GCFStruct_FreeGCFStruct(resp);
    return ret;
}
