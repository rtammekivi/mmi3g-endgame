/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct SavedFrame {
    union GdmResSlot *b3;
    union GdmResSlot *b1;
    union GdmResSlot *frame;
    int f12[5];
    const unsigned char *pc;
    int f36;
};

void GdmRes_FillArgs(struct GdmRes *res)
{
    int n = res->numArgs;
    struct SavedFrame *p;
    union GdmResSlot *next;
    int i;

    if (n <= 0)
        n = 1;
    if (n != res->args->len) {
        GdmRes_Release(res, &res->args);
        res->args = GdmRes_NewList(res, n, 0);
    }
    res->args->u.ints[0] = (int)(res->pc - res->code->texts);
    if (res->banks[1] > res->banks[3])
        next = res->frame >= res->banks[1] ? res->frame : res->banks[1];
    else
        next = res->frame >= res->banks[3] ? res->frame : res->banks[3];
    for (i = 1; i < n; i++) {
        p = (struct SavedFrame *)next - 1;
        res->args->u.ints[i] = (int)(p->pc - res->code->texts);
        if (p->b1 > p->b3)
            next = p->frame >= p->b1 ? p->frame : p->b1;
        else
            next = p->frame >= p->b3 ? p->frame : p->b3;
    }
}
