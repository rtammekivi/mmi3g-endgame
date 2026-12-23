/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_Run(struct GdmRes *res) __asm__("FUN_080a5c1c");
void GdmRes_RestoreFrame(struct GdmRes *res) __asm__("FUN_080a7ee4");
void GdmRes_StartFunc(struct GdmRes *res, int func) __asm__("FUN_080a85dc");
int GdmRes_Lookup(struct GdmRes *res, void **target, int *slot, int *id) __asm__("FUN_080a8628");

static inline struct GdmResNumber *findHandler(struct GdmRes *res, int event)
{
    struct GdmResNumber *p;
    int n;

    n = res->code->funcs[res->f132[1]].params[res->f132[2]].nnumbers;
    p = res->code->funcs[res->f132[1]].params[res->f132[2]].numbers;
    while (n-- != 0) {
        if ((int)p->name == event || (int)p->name == 0xffff)
            return p;
        p++;
    }
    n = res->code->funcs[res->f132[1]].nnumbers;
    p = res->code->funcs[res->f132[1]].numbers;
    while (n-- != 0) {
        if ((int)p->name == event || (int)p->name == 0xffff)
            return p;
        p++;
    }
    n = res->code->nconstants;
    p = res->code->constants;
    while (n-- != 0) {
        if ((int)p->name == event || (int)p->name == 0xffff)
            return p;
        p++;
    }
    return 0;
}

static inline void pushValues(struct GdmRes *res, int sp)
{
    while (res->f192[2]-- != 0)
        GdmRes_PushCopy(res, sp++);
}

static inline struct GdmResCall *nextCall(struct GdmRes *res)
{
    struct GdmResCall *call;

    for (call = res->calls; call != 0; call = call->next) {
        if (call->f12 == 1) {
            call->f12 = 2;
            return call;
        }
    }
    return 0;
}

static inline int hasCalls(struct GdmRes *res)
{
    struct GdmResCall *call;

    for (call = res->calls; call != 0; call = call->next) {
        if (call->f12 == 2)
            return 1;
    }
    return 0;
}

int GdmRes_Lookup(struct GdmRes *res, void **target, int *slot, int *id)
{
    struct GdmResCall *call = 0;
    struct GdmResNumber *handler;
    struct GdmResParam *param;
    int i;
    int sp;

    if (res == 0 || res->magic != 0x473a2d29)
        return 3;
    if (res->error != 0)
        return res->error;
    if (target == 0 || slot == 0 || id == 0) {
        res->error = 17;
        return res->error;
    }
    *id = res->f36[1];
    *slot = 0;
    *target = 0;
    GdmRes_FinishCall(res);
    res->event = res->f36[1];
    if (res->f192[3] != 0) {
        if (res->result == -1) {
            res->event = *id = res->f36[1];
            res->unwindTo = 0;
            return 0;
        }
        i = 0;
        while (i < res->f192[3] && res->result != ((int *)res->f192[4])[i])
            i++;
        if (i == res->f192[3]) {
            res->result = -1;
            res->event = *id = res->f36[1];
            res->unwindTo = 0;
            return 0;
        }
        GdmRes_Unwind(res, res->sp - res->f192[3]);
        if (res->error != 0)
            return 2;
        res->f192[3] = 0;
        GdmRes_PushInt(res, res->result);
        res->result = -1;
        res->event = res->f36[1];
    }
    for (;;) {
        if (res->ready != 0 && res->result != -1) {
            handler = findHandler(res, res->result);
            res->result = -1;
            if (handler == 0)
                return 11;
            GdmRes_SaveFrame(res);
            res->banks[3] = res->stack + res->sp;
            res->pc = res->entry = (const unsigned char *)handler->value;
            res->state = 5;
            if (res->runState == 1)
                res->f232++;
        }
        switch (res->state) {
        case 7:
            switch (GdmRes_Run(res)) {
            case 5:
                res->state = 8;
                break;
            case 3:
                *id = res->event;
                *slot = res->call;
                *target = res->unwindTo;
                return 0;
            case 6:
                GdmRes_StartEvent(res);
                break;
            case 8:
                GdmRes_StartFunc(res, res->event);
                break;
            case 10:
                GdmRes_MoveStack(res, -res->f192[2]);
                sp = res->sp;
                GdmRes_Unwind(res, res->frame - res->stack);
                GdmRes_RestoreFrame(res);
                while (res->f192[2]-- != 0)
                    GdmRes_PushCopy(res, sp++);
                break;
            case 2:
                res->event = *id = res->f36[1];
                res->unwindTo = 0;
                return 0;
            case 1:
                GdmRes_Unwind(res, res->frame - res->stack);
                GdmRes_RestoreFrame(res);
                break;
            case 7:
                break;
            case 0:
                return res->error;
            default:
                return 2;
            }
            break;
        case 5:
            switch (GdmRes_Run(res)) {
            case 5:
                res->state = 8;
                break;
            case 3:
                *id = res->event;
                *slot = res->call;
                *target = res->unwindTo;
                return 0;
            case 6:
                GdmRes_StartEvent(res);
                break;
            case 8:
                GdmRes_StartFunc(res, res->event);
                break;
            case 2:
                res->event = *id = res->f36[1];
                res->unwindTo = 0;
                return 0;
            case 1:
                GdmRes_Unwind(res, res->banks[3] - res->stack);
                GdmRes_RestoreFrame(res);
                break;
            case 7:
                break;
            case 0:
                return res->error;
            default:
                return 2;
            }
            break;
        case 0:
            switch (GdmRes_Run(res)) {
            case 1:
                res->state = 1;
                res->f104 = (int)(res->stack + res->sp);
                res->ready = 1;
                res->f120[0] = res->f64;
                res->f120[1] = 0;
                break;
            case 3:
                *id = res->event;
                *slot = res->call;
                *target = res->unwindTo;
                return 0;
            case 2:
                res->event = *id = res->f36[1];
                res->unwindTo = 0;
                return 0;
            case 0:
                return res->error;
            default:
                return 2;
            }
            break;
        case 1:
            GdmRes_Unwind(res, (union GdmResSlot *)res->f104 - res->stack);
            res->numArgs = 0;
            GdmRes_StartFunc(res, res->f120[0]);
            break;
        case 2:
            switch (GdmRes_Run(res)) {
            case 1:
                res->f132[2] = res->f120[1];
                res->f120[1] = 0;
                if (res->code->funcs[res->f132[1]].params == 0) {
                    res->error = 7;
                    return 7;
                }
                res->entry = (const unsigned char *)res->code->funcs[res->f132[1]].params[res->f132[2]].name;
                if (res->entry == 0) {
                    res->pc = res->entry =
                        (const unsigned char *)res->code->funcs[res->f132[1]].params[res->f132[2]].type;
                    res->state = 4;
                    res->banks[2] = res->stack + res->sp;
                } else {
                    res->pc = res->entry;
                    res->state = 3;
                }
                break;
            case 3:
                *id = res->event;
                *slot = res->call;
                *target = res->unwindTo;
                return 0;
            case 2:
                res->event = *id = res->f36[1];
                res->unwindTo = 0;
                return 0;
            case 0:
                return res->error;
            default:
                return 2;
            }
            break;
        case 3:
            switch (GdmRes_Run(res)) {
            case 1:
                if (GdmRes_PopInt(res) != 0) {
                    res->pc = res->entry =
                        (const unsigned char *)res->code->funcs[res->f132[1]].params[res->f132[2]].type;
                    res->state = 4;
                    res->banks[2] = res->stack + res->sp;
                } else {
                    res->f132[2]++;
                    if (res->f132[2] >= res->code->funcs[res->f132[1]].nparams) {
                        res->error = 7;
                        return 7;
                    }
                    res->pc = res->entry =
                        (const unsigned char *)res->code->funcs[res->f132[1]].params[res->f132[2]].name;
                    if (res->entry == 0) {
                        res->pc = res->entry =
                            (const unsigned char *)res->code->funcs[res->f132[1]].params[res->f132[2]].type;
                        res->state = 4;
                        res->banks[2] = res->stack + res->sp;
                    }
                }
                break;
            case 3:
                *id = res->event;
                *slot = res->call;
                *target = res->unwindTo;
                return 0;
            case 2:
                res->event = *id = res->f36[1];
                res->unwindTo = 0;
                return 0;
            case 0:
                return res->error;
            default:
                return 2;
            }
            break;
        case 6:
            GdmRes_FreeCalls(res, (union GdmResSlot *)res->f104 - res->stack);
            GdmRes_Unwind(res, (union GdmResSlot *)res->f104 - res->stack);
            res->banks[1] = 0;
            res->banks[2] = 0;
            res->banks[3] = 0;
            res->frame = 0;
            res->state = 1;
            break;
        case 9:
            GdmRes_FreeCalls(res, (union GdmResSlot *)res->f104 - res->stack);
            GdmRes_Unwind(res, (union GdmResSlot *)res->f104 - res->stack);
            res->event = *id = res->f36[2];
            res->unwindTo = 0;
            return 0;
        case 8:
            call = nextCall(res);
            if (call != 0) {
                res->event = res->f36[1];
                *id = res->f36[0];
                *slot = ++res->call;
                *target = res->unwindTo = res->stack + res->sp;
                GdmRes_PushInt(res, call->id);
                GdmRes_PushInt(res, call->func);
                return res->error;
            }
            if (hasCalls(res)) {
                res->event = *id = res->f36[1];
                res->unwindTo = 0;
                return 0;
            }
            res->state = res->f132[0];
            break;
        case 4:
            switch (GdmRes_Run(res)) {
            case 5:
                res->state = 8;
                break;
            case 3:
                *id = res->event;
                *slot = res->call;
                *target = res->unwindTo;
                return 0;
            case 6:
                GdmRes_StartEvent(res);
                break;
            case 8:
                GdmRes_StartFunc(res, res->event);
                break;
            case 9:
                GdmRes_MoveStack(res, -res->f192[2]);
                sp = res->sp;
                GdmRes_Unwind(res, res->banks[1] - res->stack);
                GdmRes_RestoreFrame(res);
                pushValues(res, sp);
                break;
            case 2:
                res->event = *id = res->f36[1];
                res->unwindTo = 0;
                return 0;
            case 1:
                GdmRes_Unwind(res, res->banks[2] - res->stack);
                res->f132[2] = 0;
                param = res->code->funcs[res->f132[1]].params;
                res->pc = res->entry = (const unsigned char *)param->name;
                res->state = 3;
                if (res->entry == 0) {
                    res->pc = res->entry = (const unsigned char *)param->type;
                    res->state = 4;
                    res->banks[2] = res->stack + res->sp;
                }
                break;
            case 4:
                GdmRes_FreeCalls(res, res->banks[2] - res->stack);
                GdmRes_Unwind(res, res->banks[2] - res->stack);
                res->f132[2] = res->target;
                res->pc = res->entry =
                    (const unsigned char *)res->code->funcs[res->f132[1]].params[res->f132[2]].type;
                break;
            case 7:
                break;
            case 0:
                return res->error;
            default:
                return 2;
            }
            break;
        }
    }
}
