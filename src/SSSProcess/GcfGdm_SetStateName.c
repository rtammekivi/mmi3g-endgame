/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

int GCFParse_ParseHeader(void *parser, const char *text, void **result);
int GCFParse_FreeGCFStruct(void *parser, void *msg);
void internStarRec_PAL_free(void *p);
int GcfGdmData_SetF72(struct GdmData *d, int v) __asm__("FUN_0804f104");
int GcfGdmData_GetF52(struct GdmData *d, void **out) __asm__("FUN_0804e9fc");
int GcfGdmData_GetF64(struct GdmData *d, void **out) __asm__("FUN_0804f04c");
int GcfGdm_ReportError(struct GdmChan *c, int src, int code) __asm__("FUN_0804c568");
int GcfGdm_BuildStateResp(char **out, void *hdr, const char *state) __asm__("FUN_080528d8");
int GcfGdm_SendError(struct GdmChan *c, int src, int code, int *result) __asm__("FUN_0804e3a0");
int GcfGdm_Send(struct GdmChan *c, char *msg) __asm__("FUN_0804e340");

int GcfGdm_SetStateName(struct GdmChan *c, const char *state) __asm__("FUN_0804c488");

int GcfGdm_SetStateName(struct GdmChan *c, const char *state)
{
    int ret = 0;
    void *parser = 0;
    void *text = 0;
    char *cmd = 0;
    void *hdr = 0;
    struct GdmData *d;
    int err;

    if (c == 0)
        return 1;
    d = c->ctx;
    GcfGdmData_SetF72(d, 0);
    GcfGdmData_GetF52(d, &parser);
    if (GcfGdmData_GetF64(d, &text) != 0) {
        ret = 4;
    } else if ((err = GCFParse_ParseHeader(parser, text, &hdr)) != 0) {
        GcfGdm_ReportError(c, 4, err);
        ret = 4;
    } else {
        if (GcfGdm_BuildStateResp(&cmd, hdr, state) != 0) {
            GcfGdm_SendError(c, 0, 25, 0);
            ret = 4;
        } else {
            if (GcfGdm_Send(c, cmd) != 0)
                ret = 4;
            internStarRec_PAL_free(cmd);
            cmd = 0;
        }
        GCFParse_FreeGCFStruct(parser, hdr);
    }
    return ret;
}
