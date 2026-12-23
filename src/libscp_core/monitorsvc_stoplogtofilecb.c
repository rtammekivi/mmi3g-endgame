#include "scp.h"

typedef struct DelMonitor {
    void *disp;
    char a4[156];
    void *files;
    StarRec_PAL_Mutex mutex;
} DelMonitor;

typedef struct DelCall {
    int type;
} DelCall;

extern const char monitorOk[] __asm__("d_00043f08") __attribute__((visibility("hidden")));
extern const char monitorError[] __asm__("d_00043fcc") __attribute__((visibility("hidden")));
extern const char monitorErrorKey[] __asm__("d_00043fdc") __attribute__((visibility("hidden")));
extern const char monitorFileNameKey[] __asm__("d_0004794c") __attribute__((visibility("hidden")));
extern const char monitorInvalidValue[] __asm__("d_00045ba0") __attribute__((visibility("hidden")));
extern const char monitorFile[] __attribute__((visibility("hidden")));

void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_CreateRespHeader(void *call, void **gcf);
int GCFStruct_GetString(void *gcf, const char *name, const char **out);
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value);
int GCFStruct_FreeGCFStruct(void *gcf);
int StarRec_LL_search(void *list, void **elem, const char *key, int (*cmp)(const char **data, const char *name));
int sMonitorSvc_ToFileCloseElem(DelMonitor *h, void **elem) __asm__("FUN_00018c04");
int sMonitorSvc_ToFileNameCmp(const char **data, const char *name) __asm__("FUN_0001887c")
    __attribute__((visibility("hidden")));
int sMonitorSvc_CBStopLogToFile(DelMonitor *h, DelCall *call) __asm__("FUN_0001e8c4");

int sMonitorSvc_CBStopLogToFile(DelMonitor *h, DelCall *call)
{
    DelMonitor *m = h;
    int ret = 0;
    void *elem = NULL;
    const char *err = monitorOk;
    void *resp = NULL;
    const char *file = NULL;
    int rc;

    if (h == NULL) {
        CDC_ThrowMsg(NULL, "sMonitorSvc_CBStopLogToFile(): invalid parameter \"pCompHandle\".", monitorFile, 9089, 1, 1);
        ret = 1;
    } else if (call == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): invalid parameter \"pCallGCFStruct\".", monitorFile, 9095, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): invalid message type received.", monitorFile, 9101, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): GCFStruct_CreateRespHeader() failed.", monitorFile, 9110, 1, 1);
        ret = 1;
    } else {
        if (GCFStruct_GetString(call, monitorFileNameKey, &file) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): GCFStruct_GetString() failed.", monitorFile, 9121, 1, 1);
            err = monitorInvalidValue;
        } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): StarRec_PAL_MutexWait() failed.", monitorFile, 9130, 1, 1);
            err = monitorError;
        } else {
            rc = StarRec_LL_search(m->files, &elem, file, sMonitorSvc_ToFileNameCmp);
            if (rc != 0) {
                if (rc == 3) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): file logging not started.", monitorFile, 9146, 0, 0);
                } else {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): StarRec_LL_search() failed.", monitorFile, 9151, 1, 1);
                    err = monitorError;
                }
            } else if (sMonitorSvc_ToFileCloseElem(m, &elem) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): sMonitorSvc_ToFileCloseElem() failed.", monitorFile, 9163, 1, 1);
                err = monitorError;
            }
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): StarRec_PAL_MutexSignal() failed.", monitorFile, 9173, 1, 1);
                err = monitorError;
            }
        }
        if (GCFStruct_AppendIdentFV(resp, monitorErrorKey, err) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): GCFStruct_AppendIdentFV() failed.", monitorFile, 9184, 1, 1);
            ret = 1;
        } else if (CDispatcher_SendGCFStruct2Router(m->disp, resp) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): CDispatcher_SendGCFStruct2Router() failed.", monitorFile, 9193, 1, 1);
            ret = 1;
        } else {
            resp = NULL;
        }
        if (resp != NULL) {
            GCFStruct_FreeGCFStruct(resp);
        }
    }
    return ret;
}
