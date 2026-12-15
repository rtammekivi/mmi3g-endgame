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

int GcfGdmData_GetMode(struct GdmData *d, int *out) __asm__("FUN_0804e804");
int GcfGdmData_SetMode(struct GdmData *d, int v) __asm__("FUN_0804e7c4");
int GcfGdmData_AddF64(struct GdmData *d, void *item) __asm__("FUN_0804eff8");
void GcfGdm_Reset(struct GdmChan *c) __asm__("FUN_0804c298");
int GcfGdm_SetStateName(struct GdmChan *c, const char *state) __asm__("FUN_0804c488");
int GcfGdm_SendError(struct GdmChan *c, int src, int code, int *result) __asm__("FUN_0804e3a0");
int GcfGdm_Send(struct GdmChan *c, char *msg) __asm__("FUN_0804e340");
int GcfGdm_BuildStateResp(char **out, struct GcfHdr *hdr, const char *state) __asm__("FUN_080528d8");
int GcfGdm_FreeMsg(char **msg) __asm__("FUN_080513e8");
int GcfGdm_Connect(struct GdmChan *c, void *req, void *params) __asm__("FUN_0804c5c4");

extern const char str_OK[] __asm__("s_0811be4c");
extern const char str_ERROR[] __asm__("s_0811be44");

int GcfGdm_CallStart2(struct GdmChan *c, void *req, struct GcfHdr *res) __asm__("FUN_0804c84c");

int GcfGdm_CallStart2(struct GdmChan *c, void *req, struct GcfHdr *res)
{
    struct GdmData *d = 0;
    char *cmd = 0;
    int mode = 0;
    int ret = 1;
    int err;

    if (c == 0 || req == 0 || res == 0) {
    } else if (d = c->ctx, res->type == 3) {
        GcfGdm_Reset(c);
        if (GcfGdm_SetStateName(c, str_OK) != 0)
            GcfGdm_SendError(c, 0, 24, 0);
    } else if (res->type == 1) {
        GcfGdmData_GetMode(d, &mode);
        if (mode != 1) {
            if (GcfGdm_BuildStateResp(&cmd, res, str_ERROR) != 0) {
                GcfGdm_SendError(c, 0, 25, 0);
            } else {
                if (GcfGdm_Send(c, cmd) != 0)
                    GcfGdm_SendError(c, 0, 24, 0);
                err = GcfGdm_FreeMsg(&cmd);
                if (err != 0)
                    GcfGdm_SendError(c, 0, err, 0);
            }
            ret = 1;
        } else {
            GcfGdmData_AddF64(d, req);
            if (GcfGdm_Connect(c, req, (void *)1) == 1) {
                GcfGdmData_SetMode(d, 2);
                ret = 2;
            }
        }
    }
    return ret;
}
