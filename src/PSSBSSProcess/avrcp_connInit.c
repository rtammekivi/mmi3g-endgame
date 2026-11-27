/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connInit(void *ctx) __asm__("FUN_082097a8");
int avrcp_connDeinit(void) __asm__("FUN_082097dc");

int avrcp_connInit(void *ctx)
{
    int ret = 0;

    if (avctp_init() != 1)
        ret = 5;
    avrcp_ctx = ctx;
    return ret;
}

int avrcp_connDeinit(void)
{
    return 0;
}
