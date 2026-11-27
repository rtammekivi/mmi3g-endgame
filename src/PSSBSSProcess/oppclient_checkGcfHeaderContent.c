/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

int oppclient_checkGcfHeaderContent(struct oppclient_module *m, struct gcf_header *msg, int type)
{
    int ret = 0;

    if (type != msg->type || msg->src_addr == 0 || msg->dest_addr == 0)
        ret = 1;
    return ret;
}
