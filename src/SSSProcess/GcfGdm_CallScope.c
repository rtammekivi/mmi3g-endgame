/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

struct GcfHdr {
    int type;
};

int GcfGdm_SendError(struct GdmChan *c, int src, int code, int *result) __asm__("FUN_0804e3a0");
int GcfGdm_Send(struct GdmChan *c, char *msg) __asm__("FUN_0804e340");
int GcfGdm_FreeMsg(char **msg) __asm__("FUN_080513e8");
int GcfGdmData_GetHandle(struct GdmData *d, int *out) __asm__("FUN_0804ebf8");
int GdmCmd_Scope(int handle, void *req, char **out) __asm__("FUN_080505e8");
int GdmResp_ErrorValue(char **out, void *a, struct GcfHdr *res, void *b, void *c, const char *state) __asm__("FUN_08052a08");

extern const char str_ERROR[] __asm__("s_0811be44");

int GcfGdm_CallScope(struct GdmChan *c, void *req, struct GcfHdr *res) __asm__("FUN_0804cb2c");

int GcfGdm_CallScope(struct GdmChan *c, void *req, struct GcfHdr *res)
{
    int err = 0;
    char *cmd = 0;
    int handle = 0;

    if (c == 0 || req == 0 || res == 0) {
    } else {
        GcfGdmData_GetHandle(c->ctx, &handle);
        if (res->type == 3) {
        } else if (res->type == 1) {
            err = GdmCmd_Scope(handle, req, &cmd);
            if (err != 0) {
                GcfGdm_SendError(c, 0, err, 0);
                if (cmd == 0 && GdmResp_ErrorValue(&cmd, 0, res, 0, 0, str_ERROR) != 0)
                    GcfGdm_SendError(c, 0, 25, 0);
            }
            if (cmd != 0) {
                if (GcfGdm_Send(c, cmd) != 0)
                    GcfGdm_SendError(c, 0, 24, 0);
                err = GcfGdm_FreeMsg(&cmd);
                if (err != 0)
                    GcfGdm_SendError(c, 0, err, 0);
            }
        }
    }
    return 1;
}
