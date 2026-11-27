/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

#define STR_EMPTY ((const char *)0x08390470)
#define STR_PARENT ((const char *)0x08390474)

struct obsrv_getReq {
    unsigned short *name;
    unsigned char op;
    int f8;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int obex_srvGet(struct obsrv *p, struct obsrv_getReq *r) __asm__("FUN_08224b1c");

int obsrv_getPath(struct obsrv *p, const char *name) __asm__("FUN_0820fc80");

int obsrv_getPath(struct obsrv *p, const char *name)
{
    int ret = 0;
    unsigned short *w = 0;
    struct obsrv_getReq r;
    unsigned short empty;

    empty = ret;
    if (p == 0)
        return 3;
    if (name == 0)
        return 3;
    if (StarRec_PAL_strcmp(name, STR_EMPTY) == 0) {
        r.name = &empty;
        r.op = 2;
        r.f8 = 1;
    } else {
        if (StarRec_PAL_strcmp(name, STR_PARENT) == 0) {
            r.name = &empty;
            r.op = 3;
            r.f8 = 0;
        } else {
            w = obsrv_wideName(name);
            if (w == 0)
                return 5;
            r.name = w;
            r.op = 2;
            r.f8 = 0;
        }
    }
    if (obex_srvGet(p, &r) != 2)
        ret = 5;
    internStarRec_PAL_free(w);
    return ret;
}
