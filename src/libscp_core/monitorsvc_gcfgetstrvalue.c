#include "scp.h"

typedef struct MonSvcStr {
    void *disp;
} MonSvcStr;

extern const char monitorFile[] __attribute__((visibility("hidden")));

void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret);
int GCFStruct_GetString(void *gcf, const char *key, char **out);
int sMonitorSvc_GCFGetStrValue(MonSvcStr *m, void *call, const char *name, char **out) __asm__("FUN_000189a0");

int sMonitorSvc_GCFGetStrValue(MonSvcStr *m, void *call, const char *name, char **out)
{
    int ret = 0;
    char *str = NULL;

    if (m == NULL) {
        CDC_ThrowMsg(NULL, "sMonitorSvc_GCFGetStrValue(): invalid parameter \"pMonitor\".", monitorFile, 2331, 1, 1);
        ret = 1;
    } else if (call == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_GCFGetStrValue(): invalid parameter \"pCallGCFStruct\".", monitorFile,
                     2337, 1, 1);
        ret = 1;
    } else if (name == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_GCFGetStrValue(): invalid parameter \"pFVName\".", monitorFile, 2343, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_GCFGetStrValue(): invalid parameter \"(*pFVName)\".", monitorFile, 2349,
                     1, 1);
        ret = 1;
    } else if (out == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_GCFGetStrValue(): invalid parameter \"ppStrValue\".", monitorFile, 2355,
                     1, 1);
        ret = 1;
    } else if (*out != NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_GCFGetStrValue(): invalid parameter \"(*ppStrValue)\".", monitorFile,
                     2361, 1, 1);
        ret = 1;
    } else if (GCFStruct_GetString(call, name, &str) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_GCFGetStrValue(): GCFStruct_GetString() failed.", monitorFile, 2370, 1, 1);
        ret = 1;
    } else {
        *out = internStarRec_PAL_calloc(StarRec_PAL_strlen(str) + 1, 1);
        if (*out == NULL) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_GCFGetStrValue(): no memory available.", monitorFile, 2385, 1, 1);
            ret = 1;
        } else {
            StarRec_PAL_strcpy(*out, str);
        }
    }
    return ret;
}
