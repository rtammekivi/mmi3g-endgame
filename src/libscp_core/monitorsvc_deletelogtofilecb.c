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
int StarRec_PAL_remove(const char *name);
int sMonitorSvc_ToFileNameCmp(const char **data, const char *name) __asm__("FUN_0001887c")
    __attribute__((visibility("hidden")));
int sMonitorSvc_CBDeleteLogToFile(DelMonitor *h, DelCall *call) __asm__("FUN_0001ebe4");

int sMonitorSvc_CBDeleteLogToFile(DelMonitor *h, DelCall *call)
{
    int ret = 0;
    DelMonitor *m = h;
    const char *err = monitorOk;
    void *resp = NULL;
    const char *file = NULL;
    void *elem = NULL;
    int rc;

    if (h == NULL) {
        CDC_ThrowMsg(NULL, "sMonitorSvc_CBDeleteLogToFile(): invalid parameter \"pCompHandle\".", monitorFile, 9266, 1,
                     1);
        ret = 1;
    } else if (call == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): invalid parameter \"pCallGCFStruct\".", monitorFile,
                     9272, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): invalid message type received.", monitorFile, 9278, 1,
                     1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): GCFStruct_CreateRespHeader() failed.", monitorFile,
                     9287, 1, 1);
        ret = 1;
    } else {
        if (GCFStruct_GetString(call, monitorFileNameKey, &file) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): GCFStruct_GetString() failed.", monitorFile, 9298,
                         1, 1);
            err = monitorInvalidValue;
        } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): StarRec_PAL_MutexWait() failed.", monitorFile,
                         9307, 1, 1);
            err = monitorError;
        } else {
            rc = StarRec_LL_search(m->files, &elem, file, sMonitorSvc_ToFileNameCmp);
            if (rc != 3) {
                if (rc == 0) {
                    CDC_ThrowMsg(m->disp,
                                 "sMonitorSvc_CBDeleteLogToFile(): file already in use and can not be deleted.",
                                 monitorFile, 9323, 0, 0);
                    err = monitorError;
                } else {
                    CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): StarRec_LL_search() failed.", monitorFile,
                                 9329, 1, 1);
                    err = monitorError;
                }
            } else {
                rc = StarRec_PAL_remove(file);
                if (rc != 0) {
                    if (rc == 4) {
                        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): specified file does not exists.",
                                     monitorFile, 9345, 0, 0);
                    } else {
                        CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): StarRec_PAL_remove() failed.",
                                     monitorFile, 9349, 1, 1);
                        err = monitorError;
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): StarRec_PAL_MutexSignal() failed.",
                             monitorFile, 9360, 1, 1);
                err = monitorError;
            }
        }
        if (GCFStruct_AppendIdentFV(resp, monitorErrorKey, err) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): GCFStruct_AppendIdentFV() failed.", monitorFile,
                         9371, 1, 1);
            ret = 1;
        } else if (CDispatcher_SendGCFStruct2Router(m->disp, resp) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBDeleteLogToFile(): CDispatcher_SendGCFStruct2Router() failed.",
                         monitorFile, 9380, 1, 1);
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
