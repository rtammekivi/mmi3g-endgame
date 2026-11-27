/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

int OPPCLIENT_abortDisconnectCb(struct oppclient_module *m, struct gcf_header *req)
{
    return 1;
}
