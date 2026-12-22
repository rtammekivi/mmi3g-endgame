/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_SetBreaks(struct GdmRes *res, unsigned int count, const unsigned int *positions)
{
    unsigned char *code;
    struct GdmResBreak *brk;
    unsigned int pos;
    unsigned int i;

    if (res == 0 || res->magic != 0x473a2d29)
        return 3;
    if (count == 0 || positions == 0)
        return 20;
    if (res->startEvent == -1)
        return 21;
    code = res->code->texts;
    for (i = 0; i < count; i++) {
        pos = positions[i];
        if (pos >= res->code->size || code[pos] > 204 || code[pos] == 162)
            return 21;
    }
    for (i = 0; i < count; i++) {
        pos = positions[i];
        if (code[pos] != 204) {
            brk = GdmResPool_Get(res, res->breakPool);
            brk->pos = pos;
            brk->old = code[pos];
            brk->next = res->breaks;
            res->breaks = brk;
            code[pos] = 204;
            if (&code[pos] == res->pc && res->runState == 3) {
                res->pc = &code[pos] + 1;
                res->runState = 2;
            }
        }
    }
    return 0;
}
