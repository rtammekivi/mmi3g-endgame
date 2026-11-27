/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

int audiopp_checkGcfHeaderContent(void *comp, struct gcf_header *message, int type)
{
    int ret = 0;

    if (type != message->type || message->src_addr == 0 || message->dest_addr == 0)
        ret = 1;
    return ret;
}
