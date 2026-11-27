/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCfg {
    char pad0[0x38];
    int f38;
};

struct ATCtx {
    char pad0[8];
    struct ATCfg *cfg;
    int grc;
};

int AT_ParamInt(void *args, int idx, int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_GetCur(struct GRemoteCtrl *grc) __asm__("FUN_08107608");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CPBRSet(struct ATCtx *at, void *args) __asm__("FUN_08115f60");

int ATCmd_CPBRSet(struct ATCtx *at, void *args)
{
    int first;
    int last;
    struct GRemoteCtrl_Elem *e;
    int rc;

    rc = AT_ParamInt(args, 0, &first);
    if (rc == 0) {
        rc = AT_ParamInt(args, 1, &last);
        if (rc == 0) {
            if (at->cfg->f38 == 4)
                rc = 3;
            else {
                e = GRemoteCtrl_Elem((struct GRemoteCtrl *)at->grc, GRemoteCtrl_GetCur((struct GRemoteCtrl *)at->grc));
                e->pb.entry[0].entryId = first;
                e->pb.entry[0].motherId = last;
                if (GRemoteCtrl_SendCmd((struct GRemoteCtrl *)at->grc, 66, e, sizeof(*e)) == 0)
                    rc = 2;
            }
        }
    }
    return AT_Result(at, rc);
}
