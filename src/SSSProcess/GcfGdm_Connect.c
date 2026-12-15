/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

typedef struct {
    char *str;
} dynstring_t;

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

int dynstring_init(dynstring_t **ds);
int dynstring_deInit(dynstring_t **ds);
int GCFParse_Parse(void *parser, const char *text, void **result);
int GCFParse_FreeGCFStruct(void *parser, void *msg);
int StarRec_PAL_TimerStart(void *handle, int ms, int (*cb)(int id, struct GdmChan *c), struct GdmChan *c, int *id);
int GcfGdmData_GetF52(struct GdmData *d, void **out) __asm__("FUN_0804e9fc");
int GcfGdmData_GetF56F60(struct GdmData *d, void **a, int *b) __asm__("FUN_0804eef4");
int GcfGdmData_SetF60(struct GdmData *d, int v) __asm__("FUN_0804eeb4");
int GcfGdmData_SetGddName(struct GdmData *d, void *gcf) __asm__("FUN_0804eca0");
int GcfGdmData_Open(struct GdmData *d, void *params, int *err, dynstring_t *ds) __asm__("FUN_0804ea54");
int GcfGdm_TimerCb(int id, struct GdmChan *c) __asm__("FUN_0804cdc8");
int GcfGdm_SendError(struct GdmChan *c, int src, int code, int *result) __asm__("FUN_0804e3a0");
int GcfGdm_Error(struct GdmChan *c, const char *msg) __asm__("FUN_0804e50c");
void GcfGdm_Reset(struct GdmChan *c) __asm__("FUN_0804c298");
int GcfGdm_SetStateName(struct GdmChan *c, const char *state) __asm__("FUN_0804c488");

extern const char str_ERROR[] __asm__("s_0811be44");

int GcfGdm_Connect(struct GdmChan *c, const char *text, void *params) __asm__("FUN_0804c5c4");

int GcfGdm_Connect(struct GdmChan *c, const char *text, void *params)
{
    int err = 0;
    int ret = 0;
    int timerId = 0;
    void *parser = 0;
    void *timer = 0;
    dynstring_t *ds = 0;
    void *gcf = 0;
    struct GdmData *d;

    ret = 2;
    if (c == 0 || text == 0) {
    } else {
        d = c->ctx;
        if (dynstring_init(&ds) == 0 && GcfGdmData_GetF52(d, &parser) == 0
            && GcfGdmData_GetF56F60(d, &timer, &timerId) == 0
            && GCFParse_Parse(parser, text, &gcf) == 0 && GcfGdmData_SetGddName(d, gcf) == 0
            && StarRec_PAL_TimerStart(timer, 1000, GcfGdm_TimerCb, c, &timerId) == 0
            && GcfGdmData_SetF60(d, timerId) == 0) {
            ret = 1;
            if (GcfGdmData_Open(d, params, &err, ds) != 0) {
                ret = 2;
                GcfGdm_SendError(c, 0, err, 0);
                GcfGdm_Error(c, ds->str);
            }
        }
        if (GCFParse_FreeGCFStruct(parser, gcf) != 0)
            ret = 2;
        if (dynstring_deInit(&ds) != 0)
            ret = 2;
    }
    __asm__("" : "+r" (ret));
    if (ret == 2) {
        GcfGdm_Reset(c);
        if (GcfGdm_SetStateName(c, str_ERROR) != 0)
            GcfGdm_SendError(c, 0, 24, 0);
    }
    return ret;
}
