/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

struct ATPin {
    int type;
    char pin[21];
    char puk[23];
};

int AT_ParamCount(void *args, int *count) __asm__("FUN_08158618");
int AT_ParamString(void *args, int idx, char *buf, int len, int *outlen) __asm__("FUN_08158330");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");

int ATCmd_CPINSet(struct ATCtx *at, void *args) __asm__("FUN_08115590");

int ATCmd_CPINSet(struct ATCtx *at, void *args)
{
    struct ATPin req;
    int count;
    int len;
    int rc;

    rc = AT_ParamCount(args, &count);
    StarRec_PAL_memset(&req, 0, sizeof(req));
    if (rc == 0) {
        if (count == 1) {
            rc = AT_ParamString(args, 0, req.pin, 20, &len);
            if (rc == 0) {
                req.type = 0;
                if (GRemoteCtrl_SendCmd(at->grc, 7, &req, sizeof(req)) == 0)
                    rc = 2;
            }
        } else {
            rc = AT_ParamString(args, 0, req.pin, 20, &len);
            if (rc == 0) {
                rc = AT_ParamString(args, 1, req.puk, 20, &len);
                if (rc == 0) {
                    req.type = 2;
                    if (GRemoteCtrl_SendCmd(at->grc, 42, &req, sizeof(req)) == 0)
                        rc = 2;
                }
            }
        }
    }
    return AT_Result(at, rc);
}
