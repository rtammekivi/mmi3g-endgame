/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

int OPPCLIENT_abortWriteCb(struct oppclient_module *m, struct gcf_header *req)
{
    int ret = 0;
    struct oppclient *inst = 0;

    bss_lock();
    if (oppclient_CheckInstance(m, req) != 0 || oppclient_checkGcfHeaderContent(m, req, 3) != 0
        || oppclient_findPendingCall(m, req, 3, &inst) != 0)
        ret = 1;
    else if (oppclient_io_disconnect(inst) != 0)
        inst->f48 = 1;
    bss_unlock();
    return ret;
}
