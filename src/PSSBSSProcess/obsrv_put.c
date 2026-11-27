/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

int obsrv_put(struct obsrv *p, void *data, unsigned short len)
{
    p->ev.code = 6;
    p->ev.a = data;
    p->ev.b = len;
    switch (obsrv_notify(p)) {
    case 0:
        if (p->st == 2)
            p->st = 1;
        break;
    case 1:
        switch (p->st) {
        case 0:
            obsrv_resume(p);
            break;
        case 1:
            p->st = 2;
            break;
        }
        break;
    }
    return 0x20;
}
