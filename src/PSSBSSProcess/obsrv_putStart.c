/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

struct obsrv_putReq {
    unsigned short *name;
    void *type;
    struct obsrv *p;
    int len;
};

int obex_srvPutBody(struct obsrv *p, struct obsrv_putReq *r, int final) __asm__("FUN_08224e18");

int obsrv_putStart(struct obsrv *p, const char *name, int a, int len, int final) __asm__("FUN_0820fd38");

int obsrv_putStart(struct obsrv *p, const char *name, int a, int len, int final)
{
    int ret = 0;
    int n;
    struct obsrv_putReq r;

    if (p == 0 || name == 0)
        return 3;
    if (p->kind != 3 || p->state != 6 || (r.name = obsrv_wideName(name)) == 0)
        ret = 5;
    else {
        r.type = 0;
        p->st = 1;
        p->get.f4 = 1;
        p->get.f8 = 0;
        p->get.more = 1;
        p->get.buf = 0;
        p->get.left = 0;
        p->get.off = 0;
        r.p = p;
        if (len >= 0)
            n = len;
        else
            n = 0;
        r.len = n;
        if (obex_srvPutBody(p, &r, final) != 2) {
            ret = 5;
            p->get.f4 = 0;
        }
        internStarRec_PAL_free(r.name);
    }
    return ret;
}
