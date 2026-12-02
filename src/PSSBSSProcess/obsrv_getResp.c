/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

int obsrv_getResp(struct obsrv *p, char *buf, unsigned int len, int more) __asm__("FUN_0820fde8");

int obsrv_getResp(struct obsrv *p, char *buf, unsigned int len, int more)
{
    int ret;

    if (p == 0)
        return 3;
    if (len != 0 && buf == 0)
        return 3;
    if (p->kind != 3)
        return 5;
    if (p->state != 6 || p->get.f4 == 0)
        return 5;
    if (p->get.f8 != 0)
        return 2;
    if (more != 0 && p->get.more == 0)
        return 3;
    p->get.f8 = 1;
    p->get.more = more;
    p->get.buf = buf;
    p->get.left = len;
    p->get.off = 0;
    return ret = obsrv_resume(p);
}
