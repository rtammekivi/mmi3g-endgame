/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

struct GdmDisp {
    int f0;
    int (*fn)(struct GdmDisp *disp, const char *msg);
};

struct GcfHdr {
    int type;
    int cmd;
    int f8;
    int f12;
    int f16;
    const char *target;
};

int GCFParse_ParseHeader(void *parser, const char *text, struct GcfHdr **result);
int GCFParse_FreeGCFStruct(void *parser, struct GcfHdr *msg);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int GcfGdmData_GetF44(struct GdmData *d, struct GdmDisp **out) __asm__("FUN_0804e89c");
int GcfGdmData_GetParser(struct GdmData *d, void **out) __asm__("FUN_0804e94c");
int GcfGdmData_GetName(struct GdmData *d, char ***out) __asm__("FUN_0804efa0");
int GcfGdm_SendError(struct GdmChan *c, int src, int code, int *result) __asm__("FUN_0804e3a0");
int GcfGdm_ChanInit(struct GdmChan *c, int state) __asm__("FUN_0804bba0");
int GcfGdm_ChanSendRack(struct GdmChan *c) __asm__("FUN_0804bb14");
void GcfGdm_ChanConfig(struct GdmChan *c, const char *msg) __asm__("FUN_0804bcb0");

extern const char str_any[] __asm__("s_0811bd58");

int GcfGdm_ChanCtrl(struct GdmChan *c, const char *msg) __asm__("FUN_0804bfb0");

int GcfGdm_ChanCtrl(struct GdmChan *c, const char *msg)
{
    int ret = 0;
    struct GdmDisp *disp = 0;
    void *parser = 0;
    struct GcfHdr *hdr = 0;
    char **name = 0;
    struct GdmData *d;

    if (c == 0 || msg == 0) {
        ret = 1;
    } else {
        d = c->ctx;
        if (GcfGdmData_GetF44(d, &disp) != 0) {
            ret = 4;
        } else {
            if (GcfGdmData_GetParser(d, &parser) != 0 || GcfGdmData_GetName(d, &name) != 0) {
                ret = 4;
            } else if (GCFParse_ParseHeader(parser, msg, &hdr) != 0) {
                GcfGdm_SendError(c, 4, 18, 0);
                ret = 4;
            } else {
                if (hdr->type == 5
                    && (StarRec_PAL_strncmp(*name, hdr->target, StarRec_PAL_strlen(*name)) == 0
                        || StarRec_PAL_strncmp(str_any, hdr->target, 1) == 0)) {
                    switch (hdr->cmd) {
                    case 12:
                        if (GcfGdm_ChanInit(c, 2) != 0 || GcfGdm_ChanSendRack(c) != 0)
                            ret = 4;
                        break;
                    case 8:
                        GcfGdm_ChanConfig(c, msg);
                        break;
                    }
                }
                if (GCFParse_FreeGCFStruct(parser, hdr) != 0) {
                    GcfGdm_SendError(c, 4, 20, 0);
                    ret = 4;
                }
            }
            if (disp->fn(disp, msg) != 0)
                ret = 4;
        }
    }
    return ret;
}
