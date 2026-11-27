/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx;

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ExecData(struct ATCtx *at, unsigned int cmd, const void *data, int len) __asm__("FUN_08114c10");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CMGLSet(struct ATCtx *at, void *args) __asm__("FUN_081166f8");

int ATCmd_CMGLSet(struct ATCtx *at, void *args)
{
    unsigned int stat;
    int rc;

    rc = AT_ParamInt(args, 0, &stat);
    if (rc == 0) {
        if (stat > 4)
            rc = 3;
        else
            AT_ExecData(at, 48, &stat, 1);
    }
    return AT_Result(at, rc);
}
