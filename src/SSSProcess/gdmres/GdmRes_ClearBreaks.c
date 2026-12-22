/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_ClearBreaks(struct GdmRes *res, unsigned int count, const unsigned int *positions)
{
    unsigned char *code;
    struct GdmResBreak *brk;
    struct GdmResBreak **link;
    unsigned int pos;
    unsigned int i;

    if (res == 0 || res->magic != 0x473a2d29)
        return 3;
    if (count == 0 || positions == 0)
        return 20;
    code = res->code->texts;
    for (i = 0; i < count; i++) {
        pos = positions[i];
        if (pos >= res->code->size)
            return 21;
    }
    for (i = 0; i < count; i++) {
        pos = positions[i];
        brk = res->breaks;
        link = &res->breaks;
        while (brk != 0 && brk->pos != pos) {
            link = &brk->next;
            brk = brk->next;
        }
        if (brk != 0) {
            code[pos] = brk->old;
            *link = brk->next;
            GdmResPool_Put(res->breakPool, &brk);
            if (&code[pos] + 1 == res->pc && res->runState == 2) {
                res->pc = &code[pos];
                res->runState = 3;
            }
        }
    }
    return 0;
}
