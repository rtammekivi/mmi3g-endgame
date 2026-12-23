#include "scp.h"

typedef struct DelMonitor {
    void *disp;
    char a4[156];
    void *files;
    StarRec_PAL_Mutex mutex;
} DelMonitor;

typedef enum LogMode {
    LOG_MODE_ALL,
    LOG_MODE_DATA,
    LOG_MODE_HEADER
} LogMode;

typedef struct ToFileData {
    char *name;
    void *file;
    int left;
    int max;
    char *mainId;
    char *subId;
    LogMode mode;
} ToFileData;

typedef struct DelCall {
    int type;
} DelCall;

extern const char monitorOk[] __asm__("d_00043f08") __attribute__((visibility("hidden")));
extern const char monitorError[] __asm__("d_00043fcc") __attribute__((visibility("hidden")));
extern const char monitorErrorKey[] __asm__("d_00043fdc") __attribute__((visibility("hidden")));
extern const char monitorInvalidValue[] __asm__("d_00045ba0") __attribute__((visibility("hidden")));
extern const char monitorFile[] __attribute__((visibility("hidden")));
extern const char fopenMode[] __asm__("d_00044434") __attribute__((visibility("hidden")));
static const char startNoHandle[] __attribute__((aligned(4))) =
    "sMonitorSvc_CBStartLogToFile(): invalid parameter \"pCompHandle\".";
static const char startNoCall[] __attribute__((aligned(4))) =
    "sMonitorSvc_CBStartLogToFile(): invalid parameter \"pCallGCFStruct\".";
static const char startBadType[] __attribute__((aligned(4))) =
    "sMonitorSvc_CBStartLogToFile(): invalid message type received.";
static const char startRespFailed[] __attribute__((aligned(4))) =
    "sMonitorSvc_CBStartLogToFile(): GCFStruct_CreateRespHeader() failed.";
const char monitorFileNameKey[] __attribute__((visibility("hidden"), aligned(4))) = "file_name";

void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_CreateRespHeader(void *call, void **gcf);
int GCFStruct_GetInteger(void *gcf, const char *name, int **out);
int GCFStruct_GetIdentifier(void *gcf, const char *name, const char **out);
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value);
int GCFStruct_FreeGCFStruct(void *gcf);
int StarRec_LL_addLast(void *list, void *item);
void *StarRec_PAL_fopen(const char *name, const char *mode);
int StarRec_LL_search(void *list, void *elem, const char *key, int (*cmp)(const char **data, const char *name));
int sMonitorSvc_ToFileCloseElem(DelMonitor *h, void *elem) __asm__("FUN_00018c04");
int sMonitorSvc_ToFileNameCmp(const char **data, const char *name) __asm__("FUN_0001887c")
    __attribute__((visibility("hidden")));
int sMonitorSvc_GCFGetStrValue(DelMonitor *h, DelCall *call, const char *key, char **out) __asm__("FUN_000189a0");
int sMonitorSvc_CBStartLogToFile(DelMonitor *h, DelCall *call) __asm__("FUN_0001e1c0");

static __inline__ int sMonitorSvc_GCFGetLogMode(DelMonitor *m, DelCall *call, LogMode *mode)
{
    int ret = 0;
    const char *value = NULL;

    if (m == NULL) {
        CDC_ThrowMsg(NULL, "sMonitorSvc_GCFGetLogMode(): invalid parameter \"pMonitor\".", monitorFile, 2449, 1, 1);
        ret = 1;
    } else if (call == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_GCFGetLogMode(): invalid parameter \"pCallGCFStruct\".",
                     monitorFile, 2455, 1, 1);
        ret = 1;
    } else if (GCFStruct_GetIdentifier(call, "log_mode", &value) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_GCFGetLogMode(): GCFStruct_GetIdentifier() failed.",
                     monitorFile, 2464, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_strcmp(value, "MONITOR_LOG_MODE_ALL") == 0) {
        *mode = LOG_MODE_ALL;
    } else if (StarRec_PAL_strcmp(value, "MONITOR_LOG_MODE_DATA") == 0) {
        *mode = LOG_MODE_DATA;
    } else if (StarRec_PAL_strcmp(value, "MONITOR_LOG_MODE_HEADER") == 0) {
        *mode = LOG_MODE_HEADER;
    } else {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_GCFGetLogMode(): invalid logging mode value.", monitorFile, 2488, 1, 1);
        ret = 1;
    }
    return ret;
}

int sMonitorSvc_CBStartLogToFile(DelMonitor *h, DelCall *call)
{
    DelMonitor *m = h;
    int ret = 0;
    ToFileData *data = NULL;
    void *resp = NULL;
    char *file = NULL;
    char *mainId = NULL;
    char *subId = NULL;
    int *size = NULL;
    LogMode mode = LOG_MODE_ALL;
    void *elem = NULL;
    const char *err = monitorOk;
    int rc;

    if (h == NULL) {
        CDC_ThrowMsg(NULL, startNoHandle, monitorFile, 8786, 1, 1);
        ret = 1;
    } else if (call == NULL) {
        CDC_ThrowMsg(h->disp, startNoCall, monitorFile, 8792, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(h->disp, startBadType, monitorFile, 8798, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(m->disp, startRespFailed, monitorFile, 8807, 1, 1);
        ret = 1;
    } else {
        if (sMonitorSvc_GCFGetStrValue(m, call, monitorFileNameKey, &file) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): sMonitorSvc_GCFGetStrValue() failed.",
                         monitorFile, 8819, 1, 1);
            err = monitorInvalidValue;
        } else if (StarRec_PAL_strlen(file) == 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): invalid string length of \"file_name\".",
                         monitorFile, 8826, 1, 1);
            err = monitorInvalidValue;
        } else if (GCFStruct_GetInteger(call, "max_file_size", &size) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): GCFStruct_GetInteger() failed.",
                         monitorFile, 8833, 1, 1);
            err = monitorInvalidValue;
        } else if (*size != -1 && *size <= 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): invalid value for \"max_file_size\".",
                         monitorFile, 8840, 1, 1);
            err = monitorInvalidValue;
        } else if (sMonitorSvc_GCFGetStrValue(m, call, "main_id_name", &mainId) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): sMonitorSvc_GCFGetStrValue() failed.",
                         monitorFile, 8847, 1, 1);
            err = monitorInvalidValue;
        } else if ((unsigned)(StarRec_PAL_strlen(mainId) - 1) > 3) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): invalid string length of \"main_id_name\".",
                         monitorFile, 8858, 1, 1);
            err = monitorInvalidValue;
        } else if (sMonitorSvc_GCFGetStrValue(m, call, "sub_id_name", &subId) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): sMonitorSvc_GCFGetStrValue() failed.",
                         monitorFile, 8865, 1, 1);
            err = monitorInvalidValue;
        } else if (sMonitorSvc_GCFGetLogMode(m, call, &mode) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): sMonitorSvc_GCFGetLogMode() failed.",
                         monitorFile, 8872, 1, 1);
            err = monitorInvalidValue;
        } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): StarRec_PAL_MutexWait() failed.",
                         monitorFile, 8881, 1, 1);
            err = monitorError;
        } else {
            rc = StarRec_LL_search(m->files, &elem, file, sMonitorSvc_ToFileNameCmp);
            if (rc != 3) {
                if (rc == 0) {
                    CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): file already in use.",
                                 monitorFile, 8897, 0, 0);
                    err = monitorError;
                } else {
                    CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): StarRec_LL_search() failed.",
                                 monitorFile, 8903, 1, 1);
                    err = monitorError;
                }
            } else if ((data = internStarRec_PAL_calloc(1, 28)) == NULL) {
                CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): no memory available.", monitorFile, 8917, 1, 1);
                err = monitorError;
            } else {
                data->name = file;
                data->mainId = mainId;
                data->subId = subId;
                data->mode = mode;
                data->max = *size;
                file = NULL;
                mainId = NULL;
                subId = NULL;
                if (data->max != -1) {
                    data->left = data->max;
                }
                data->file = StarRec_PAL_fopen(data->name, fopenMode);
                if (data->file == NULL) {
                    CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): StarRec_PAL_fopen() failed.",
                                 monitorFile, 8948, 1, 1);
                    err = monitorError;
                } else if (StarRec_LL_addLast(m->files, data) != 0) {
                    CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): StarRec_LL_addLast() failed.",
                                 monitorFile, 8959, 1, 1);
                    err = monitorError;
                } else {
                    data = NULL;
                }
            }
            if (data != NULL) {
                register ToFileData **p __asm__("r5") = &data;

                sMonitorSvc_ToFileCloseElem(m, p);
            }
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): StarRec_PAL_MutexSignal() failed.",
                             monitorFile, 8984, 1, 1);
                err = monitorError;
            }
        }
        if (GCFStruct_AppendIdentFV(resp, monitorErrorKey, err) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): GCFStruct_AppendIdentFV() failed.",
                         monitorFile, 8996, 1, 1);
            ret = 1;
        } else if (CDispatcher_SendGCFStruct2Router(m->disp, resp) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStartLogToFile(): CDispatcher_SendGCFStruct2Router() failed.",
                         monitorFile, 9005, 1, 1);
            ret = 1;
        } else {
            resp = NULL;
        }
        if (resp != NULL) {
            GCFStruct_FreeGCFStruct(resp);
        }
        if (file != NULL) {
            internStarRec_PAL_free(file);
            file = NULL;
        }
        if (mainId != NULL) {
            internStarRec_PAL_free(mainId);
            mainId = NULL;
        }
        if (subId != NULL) {
            internStarRec_PAL_free(subId);
            subId = NULL;
        }
    }
    return ret;
}
