/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_NewCall(struct GdmRes *res) __asm__("FUN_080a5aa0");
int GdmRes_FetchOp(struct GdmRes *res, unsigned long *op) __asm__("FUN_080a4e98");

static inline int GdmRes_IsCalled(struct GdmRes *res, int func)
{
    struct GdmResCall *call;

    for (call = res->calls; call != 0; call = call->next)
        if (call->func == func)
            return 1;
    return 0;
}

static inline unsigned int GdmRes_GetBreakOp(struct GdmRes *res, unsigned int pos)
{
    struct GdmResBreak *entry;

    for (entry = res->breaks; entry != 0; entry = entry->next)
        if (entry->pos == pos)
            return entry->old;
    res->error = 2;
    return 201;
}

int GdmRes_FetchOp(struct GdmRes *res, unsigned long *op)
{
    int pos;
    int state;
    const unsigned char *pc;

    if (op == 0)
        return 2;
    if (res->startEvent == -1) {
        *op = *res->pc++;
        return 3;
    }
    pos = res->pc - res->code->texts;
    if (res->runState == 2 || res->runState == 3) {
        if (GdmRes_IsCalled(res, res->startEvent))
            return 1;
        state = res->runState;
        if (state == 2)
            pos--;
        GdmRes_PopInt(res);
        res->f236 = GdmRes_PopInt(res);
        res->f232 = pos;
        res->runState = res->f236 >= pos;
        if (state == 2) {
            *op = GdmRes_GetBreakOp(res, pos);
            return res->error != 0 ? 2 : 3;
        }
    } else if (pos > res->f236 || pos < res->f232) {
        GdmRes_FillArgs(res);
        res->event = res->startEvent;
        GdmRes_AddRef(res->args);
        GdmRes_PushRef(res, res->args);
        GdmRes_NewCall(res);
        if (res->error != 0)
            return 2;
        res->unwindTo = res->stack + res->sp - 1;
        pc = res->pc;
        res->runState = 3;
        if (*pc == 204) {
            res->pc = pc + 1;
            res->runState = 2;
        }
        return 0;
    }
    *op = *res->pc++;
    return 3;
}
