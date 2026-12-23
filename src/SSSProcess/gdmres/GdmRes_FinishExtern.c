/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_FinishExtern(struct GdmRes *res, int id) __asm__("FUN_080a80e4");

int GdmRes_FinishExtern(struct GdmRes *res, int id)
{
    int len;
    struct GdmResCall *call;
    struct GdmResCall **link;
    struct GdmResExtern *func;
    struct GdmResValue *value;
    union GdmResSlot *args;
    int nparams;
    unsigned char *types;
    int *values;
    unichar *text;
    int i;
    int j;

    if (res == 0 || res->magic != 0x473a2d29)
        return 3;
    if (res->call == id)
        GdmRes_FinishCall(res);
    for (link = &res->calls; *link != 0; link = &(*link)->next) {
        if ((*link)->id == id) {
            call = *link;
            *link = (*link)->next;
            if (res->code->externs[call->func].f8 & 1) {
                func = &res->code->externs[call->func];
                args = res->stack + call->sp;
                nparams = func->nparams;
                types = func->types;
                values = func->values;
                for (i = 0; i < nparams; i++) {
                    if (types[i] == 1 || types[i] == 2 || types[i] == 3) {
                        args[i].value = values[i];
                    } else if (types[i] == 5) {
                        text = GdmRes_GetString(res, values[i], &len);
                        value = GdmRes_NewString(res, len);
                        if (res->error != 0 || value == 0)
                            return res->error;
                        for (j = 0; j < len; j++)
                            value->u.str[j] = text[j];
                        args[i].ref = value;
                    }
                }
            }
            GdmResPool_Put(res->callPool, &call);
            return 0;
        }
    }
    return 19;
}
