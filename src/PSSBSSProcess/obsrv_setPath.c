/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

struct obsrv_pathReq {
    void *name;
    int f4;
    struct obsrv *p;
    int fc;
};

int obex_srvSetPath(struct obsrv *p, struct obsrv_pathReq *r, int flags) __asm__("FUN_08224c74");
int obex_srvAbort(struct obsrv *p) __asm__("FUN_08224a84");
int obsrv_setPath(struct obsrv *p, const char *name) __asm__("FUN_0820edc8");

int obsrv_setPath(struct obsrv *p, const char *name)
{
    int ret = 0;
    void *w;
    struct obsrv_pathReq req;

    if (p == 0)
        return 3;
    if (name == 0)
        return 3;
    p->st = 2;
    w = obsrv_wideName(name);
    if (w != 0) {
        req.name = w;
        req.f4 = 0;
        req.p = p;
        req.fc = 0;
        if (obex_srvSetPath(p, &req, 0) != 2)
            ret = 5;
    } else
        ret = 5;
    internStarRec_PAL_free(w);
    return ret;
}

int obsrv_abort(struct obsrv *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (obex_srvAbort(p) != 0)
        ret = 5;
    p->st = 2;
    return ret;
}
