/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "btio.h"
#include "obsrv.h"

int btio_status(int r)
{
    switch ((unsigned)r) {
    case 1:
        return -6;
    case 0:
    case 2:
        return 0;
    case 18:
        return -7;
    }
    return -1;
}


int obsrv_notify(struct obsrv *p)
{
    int ret = 1;
    int code = p->ev.code;

    if (p->busy == 0) {
        if (p->cb != 0) {
            if (code != 0)
                ret = p->cb(&p->ev, p->ctx);
        }
    }
    if ((unsigned)(code - 2) > 1)
        p->ev.code = 0;
    return ret;
}
