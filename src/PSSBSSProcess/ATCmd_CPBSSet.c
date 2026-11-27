/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
unsigned int GRemoteCtrl_NameToId(const char *name) __asm__("FUN_0810762c");
void GRemoteCtrl_SetCur(struct GRemoteCtrl *grc, int v) __asm__("FUN_0810761a");
void AT_Ok(struct ATCtx *at) __asm__("FUN_08114d30");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CPBSSet(struct ATCtx *at, void *args) __asm__("FUN_08115eb4");

int ATCmd_CPBSSet(struct ATCtx *at, void *args)
{
    char name[5];
    unsigned int len;
    unsigned int id;
    int rc;

    StarRec_PAL_memset(name, 0, sizeof(name));
    rc = AT_ParamString(args, 0, name, sizeof(name), &len);
    if (rc == 0) {
        id = GRemoteCtrl_NameToId(name);
        if (id > 12)
            rc = 3;
        else {
            GRemoteCtrl_SetCur(at->grc, id);
            AT_Ok(at);
        }
    }
    return AT_Result(at, rc);
}
