/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
unsigned int GRemoteCtrl_NameToId(const char *name) __asm__("FUN_0810762c");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
void AT_Ok(struct ATCtx *at) __asm__("FUN_08114d30");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int ATCmd_CPBIDEdit(struct ATCtx *at, void *args) __asm__("FUN_08115268");

int ATCmd_CPBIDEdit(struct ATCtx *at, void *args)
{
    char name[4];
    unsigned int len;
    unsigned int n;
    struct GRemoteCtrl_Elem *e;
    int rc;

    rc = AT_ParamString(args, 0, name, 3, &len);
    if (rc != 0)
        goto out;
    rc = AT_ParamInt(args, 1, &n);
    if (rc != 0)
        goto out;
    if (n > 1 || (e = GRemoteCtrl_Elem(at->grc, GRemoteCtrl_NameToId(name))) == 0) {
        rc = 3;
        goto out;
    }
    AT_Ok(at);
    e->editable = n == 1;
out:
    return AT_Result(at, rc);
}
