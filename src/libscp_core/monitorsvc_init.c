#include "scp.h"

typedef struct MonitorIfVt {
    void *init;
    void *deInit;
    void *a8;
    void *start;
} MonitorIfVt;

typedef struct MonitorOwner {
    const char *name;
    int a4;
    MonitorIfVt *vt;
} MonitorOwner;

typedef struct MonitorHandle {
    void *queue;
    int a4[4];
    void *config;
    int a24[4];
    int flags;
    int a44[5];
    int monitoringEnable;
} MonitorHandle;

typedef struct MonitorSvc {
    void *disp;
    MonitorOwner *owner;
    int preBufferSize;
    StarRec_PAL_Thread receiveThread;
    StarRec_PAL_Thread sendThread;
    StarRec_PAL_Thread readFileThread;
    MsgQueue *queue;
    void *com;
    int comStatus;
    void *router;
    int mode;
    StarRec_PAL_Mutex mutex44;
    StarRec_PAL_Mutex mutex48;
    int receiveFileEnable;
    int fileIndex;
    int fileWritten;
    struct StarRec_PAL_File *file;
    int fileCount;
    int logFileSize;
    int logFileCount;
    char *fileName;
    int fileOpen;
    int a88;
    int receiveEnable;
    int monitoringEnable;
    void *config;
    int a104;
    int a108;
    MonitorHandle *handle;
    int headerEnable;
    int linefeedEnable;
    int fileHeaderEnable;
    StarRec_PAL_Sema sema;
    int receiving;
    int sending;
    int running;
    void *list;
    StarRec_PAL_Mutex mutex148;
    int a152;
    void *parser;
    void *toFile;
    StarRec_PAL_Mutex toFileMutex;
} MonitorSvc;

extern int sendErrors __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_AddCallMsgListener(void *d, const char *name, const char *call, const char *params,
                                   const char *results, void *cb, void *arg);
int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *out);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *out);
int ConfigMgr_GetValueStringDef(void *c, const char *section, const char *key, const char *def, const char **text,
                                int *len);
int ConfigMgr_GetValueString(void *c, const char *section, const char *key, const char **text, int *len);
int StarRec_LL_init(void *ll);
int GCFParse_Init(void *parser);
int monitorSvcDeInit(MonitorSvc **pp);
int SSSMonitor_GetMonitorHandle(MonitorHandle **handle) __asm__("FUN_0001ef2c");
int sCDispatcher_GetRouterHandle(void *disp, void **router) __attribute__((visibility("hidden")));
int sMonitorSvc_ReceiveThread(void *arg) __asm__("FUN_00018da8") __attribute__((visibility("hidden")));
int sMonitorSvc_SendThread(void *arg) __asm__("FUN_0001cd04") __attribute__((visibility("hidden")));
int sMonitorSvc_ReadFileThread(void *arg) __asm__("FUN_00019240") __attribute__((visibility("hidden")));

int sMonitorSvc_CBStart(void *arg, void *msg) __asm__("FUN_0001cb78") __attribute__((visibility("hidden")));
int sMonitorSvc_CBStop(void *arg, void *msg) __asm__("FUN_0001c9f0") __attribute__((visibility("hidden")));
int sMonitorSvc_CBSetRouterCallback(void *arg, void *msg) __asm__("FUN_0001c8ec") __attribute__((visibility("hidden")));
int sMonitorSvc_CBRemoveRouterCallback(void *arg, void *msg)
    __asm__("FUN_0001c7f4") __attribute__((visibility("hidden")));
int sMonitorSvc_CBSetConfig(void *arg, void *msg) __asm__("FUN_0001bfac") __attribute__((visibility("hidden")));
int sMonitorSvc_CBGetConfig(void *arg, void *msg) __asm__("FUN_0001bc00") __attribute__((visibility("hidden")));
int sMonitorSvc_CBSetMsgEvent(void *arg, void *msg) __asm__("FUN_0001b108") __attribute__((visibility("hidden")));
int sMonitorSvc_CBReInit(void *arg, void *msg) __asm__("FUN_0001dfb8") __attribute__((visibility("hidden")));
int sMonitorSvc_CBStartLogToFile(void *arg, void *msg) __asm__("FUN_0001e1c0") __attribute__((visibility("hidden")));
int sMonitorSvc_CBStopLogToFile(void *arg, void *msg) __asm__("FUN_0001e8c4") __attribute__((visibility("hidden")));
int sMonitorSvc_CBDeleteLogToFile(void *arg, void *msg) __asm__("FUN_0001ebe4") __attribute__((visibility("hidden")));

static const char msgGetHandle[] __attribute__((aligned(4))) =
    "monitorSvcInit(): SSSMonitor_GetMonitorHandle() failed.";
static const char msgNoMemory[] __attribute__((aligned(4))) = "monitorSvcInit(): no memory available.";
static const char msgInvalidParameter[] __attribute__((aligned(4))) = "monitorSvcCheckDefValues(): invalid parameter.";
static const char keyPreBufferSize[] __attribute__((aligned(4))) = "PreBufferSize";
static const char msgGetIntegerDef[] __attribute__((aligned(4))) =
    "monitorSvcCheckDefValues(): configMgrGetValueIntegerElemDef() failed.";
static const char keyReceiveEnable[] __attribute__((aligned(4))) = "ReceiveEnable";
static const char keyReceiveFileEnable[] __attribute__((aligned(4))) = "ReceiveFileEnable";
static const char keyMonitoringEnable[] __attribute__((aligned(4))) = "MonitoringEnable";
static const char keyHeaderEnable[] __attribute__((aligned(4))) = "HeaderEnable";
static const char keyLinefeedEnable[] __attribute__((aligned(4))) = "LinefeedEnable";
static const char keyFileHeaderEnable[] __attribute__((aligned(4))) = "FileHeaderEnable";
const char monitorKeyLogFileSize[] __attribute__((visibility("hidden"), aligned(4))) = "LogFileSize";
const char monitorEmptyText[] __attribute__((visibility("hidden"), aligned(4))) = "";
static const char msgGetStringDef[] __attribute__((aligned(4))) =
    "monitorSvcCheckDefValues(): ConfigMgr_GetValueStringDef() failed.";
const char monitorKeyLogFileCount[] __attribute__((visibility("hidden"), aligned(4))) = "LogFileCount";
const char monitorKeyLogFileName[] __attribute__((visibility("hidden"), aligned(4))) = "LogFileName";

static __inline__ __attribute__((always_inline)) int monitorSvcCheckDefValues(MonitorSvc *m, void *config, void *store)
{
    int ret = 0;
    int rc;
    const char *text;
    int len;
    const char *name = NULL;
    int nameLen = 0;

    if (m == NULL || (config == NULL) != 0) {
        CDispatcher_SendError2Router(m->disp, msgInvalidParameter);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(config, m->owner->name, keyPreBufferSize, 0, 1, 1000, 10,
                                                &m->preBufferSize) != 0) {
        CDispatcher_SendError2Router(m->disp, msgGetIntegerDef);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(config, m->owner->name, keyReceiveEnable, 0, 0, 1, 0,
                                                &m->receiveEnable) != 0) {
        CDispatcher_SendError2Router(m->disp, msgGetIntegerDef);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(config, m->owner->name, keyReceiveFileEnable, 0, 0, 1, 0,
                                                &m->receiveFileEnable) != 0) {
        CDispatcher_SendError2Router(m->disp, msgGetIntegerDef);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(config, m->owner->name, keyMonitoringEnable, 0, 0, 1, 0,
                                                &m->monitoringEnable) != 0) {
        CDispatcher_SendError2Router(m->disp, msgGetIntegerDef);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(config, m->owner->name, keyHeaderEnable, 0, 0, 1, 0,
                                                &m->headerEnable) != 0) {
        CDispatcher_SendError2Router(m->disp, msgGetIntegerDef);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(config, m->owner->name, keyLinefeedEnable, 0, 0, 1, 1,
                                                &m->linefeedEnable) != 0) {
        CDispatcher_SendError2Router(m->disp, msgGetIntegerDef);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(config, m->owner->name, keyFileHeaderEnable, 0, 0, 1, 1,
                                                &m->fileHeaderEnable) != 0) {
        CDispatcher_SendError2Router(m->disp, msgGetIntegerDef);
        ret = 1;
    } else {
        len = 0;
        text = NULL;
        if (ConfigMgr_GetValueStringDef(config, m->owner->name, monitorKeyLogFileSize, monitorEmptyText, &text, &len) != 0) {
            CDispatcher_SendError2Router(m->disp, msgGetStringDef);
            ret = 1;
        } else {
            if (len == 2 && text[0] == '-' && text[1] == '1') {
                m->logFileSize = -1;
            }
            if (m->logFileSize != -1) {
                if (ConfigMgr_GetValueIntegerElemDef(config, m->owner->name, monitorKeyLogFileSize, 0, 1058, 0x100000,
                                                     0x32000,
                                                     &m->logFileSize) != 0) {
                    CDispatcher_SendError2Router(m->disp, msgGetIntegerDef);
                    ret = 1;
                }
            }
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueIntegerElemDef(config, m->owner->name, monitorKeyLogFileCount, 0, 1, 100, 5,
                                                 &m->logFileCount) != 0) {
                CDispatcher_SendError2Router(m->disp, msgGetIntegerDef);
                ret = 1;
            } else if (ConfigMgr_GetValueStringDef(config, m->owner->name, monitorKeyLogFileName, "Log", &name,
                                                   &nameLen) != 0) {
                CDispatcher_SendError2Router(m->disp, msgGetIntegerDef);
                ret = 1;
            } else if ((m->fileName = internStarRec_PAL_calloc(nameLen + 1, 1)) == NULL) {
                CDispatcher_SendError2Router(m->disp, "monitorSvcCheckDefValues(): StarRec_PAL_calloc() failed");
                ret = 1;
            } else if (StarRec_PAL_strncpy(m->fileName, name, nameLen) == 0) {
                CDispatcher_SendError2Router(m->disp, "monitorSvcCheckDefValues(): StarRec_PAL_strncpy() failed");
                ret = 1;
            } else {
                if (m->handle != NULL) {
                    m->handle->monitoringEnable = m->monitoringEnable;
                }
                m->fileName[nameLen] = '\0';
                rc = ConfigMgr_GetValueIntegerElem(store, m->owner->name, keyPreBufferSize, 0, &m->preBufferSize);
                if (rc != 0 && rc != 9) {
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcCheckDefValues(): configMgrGetValueIntegerElem() failed.");
                    ret = 1;
                } else {
                    rc = ConfigMgr_GetValueIntegerElem(store, m->owner->name, keyReceiveEnable, 0, &m->receiveEnable);
                }
                if (ret == 0 && rc != 0 && rc != 9) {
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcCheckDefValues(): configMgrGetValueIntegerElem() failed.");
                    ret = 1;
                } else {
                    rc = ConfigMgr_GetValueIntegerElem(store, m->owner->name, keyReceiveFileEnable, 0,
                                                       &m->receiveFileEnable);
                }
                if (ret == 0 && rc != 0 && rc != 9) {
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcCheckDefValues(): configMgrGetValueIntegerElem() failed.");
                    ret = 1;
                } else {
                    rc = ConfigMgr_GetValueIntegerElem(store, m->owner->name, keyMonitoringEnable, 0,
                                                       &m->monitoringEnable);
                }
                if (ret == 0 && rc != 0 && rc != 9) {
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcCheckDefValues(): configMgrGetValueIntegerElem() failed.");
                    ret = 1;
                } else {
                    len = 0;
                    rc = ConfigMgr_GetValueStringDef(store, m->owner->name, monitorKeyLogFileSize, monitorEmptyText, &text,
                                                     &len);
                }
                if (ret == 0 && rc != 0 && rc != 9) {
                    CDispatcher_SendError2Router(m->disp, msgGetStringDef);
                    ret = 1;
                } else {
                    if (len == 2 && text[0] == '-' && text[1] == '1') {
                        m->logFileSize = -1;
                    }
                    if (m->logFileSize != -1) {
                        rc = ConfigMgr_GetValueIntegerElem(store, m->owner->name, monitorKeyLogFileSize, 0,
                                                           &m->logFileSize);
                    }
                }
                if (ret == 0 && rc != 0 && rc != 9) {
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcCheckDefValues(): configMgrGetValueIntegerElem() failed.");
                    ret = 1;
                } else {
                    rc = ConfigMgr_GetValueIntegerElem(store, m->owner->name, monitorKeyLogFileCount, 0,
                                                       &m->logFileCount);
                }
                if (ret == 0 && rc != 0 && rc != 9) {
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcCheckDefValues(): configMgrGetValueIntegerElem() failed.");
                    ret = 1;
                } else {
                    rc = ConfigMgr_GetValueString(store, m->owner->name, monitorKeyLogFileName, &name, &nameLen);
                    switch (rc) {
                    case 0:
                        if (m->fileName != NULL) {
                            internStarRec_PAL_free(m->fileName);
                        }
                        if ((m->fileName = internStarRec_PAL_calloc(nameLen + 1, 1)) == NULL) {
                            CDispatcher_SendError2Router(m->disp,
                                                         "monitorSvcCheckDefValues(): StarRec_PAL_calloc() failed");
                            ret = 1;
                        } else if (StarRec_PAL_strncpy(m->fileName, name, nameLen) == 0) {
                            CDispatcher_SendError2Router(m->disp,
                                                         "monitorSvcCheckDefValues(): StarRec_PAL_strncpy() failed");
                            ret = 1;
                        } else {
                            m->fileName[nameLen] = '\0';
                        }
                        break;
                    case 9:
                        break;
                    default:
                        CDispatcher_SendError2Router(m->disp,
                                                     "monitorSvcCheckDefValues(): ConfigMgr_GetValueString() failed.");
                        ret = 1;
                        break;
                    }
                }
            }
        }
    }
    return ret;
}

static __inline__ int monitorSvcRegisterCallbacks(MonitorSvc *m)
{
    int ret = 0;

    if (m == NULL) {
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_Start",
                                              "LogMode:[LogToFile, LogToCom, LogToBoth]",
                                              "monitor_error:[MONITOR_TIMEOUT, MONITOR_OK, MONITOR_ERROR, "
                                              "MONITOR_INVALID_VALUE]",
                                              sMonitorSvc_CBStart, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_Stop",
                                              monitorEmptyText,
                                              "monitor_error:[MONITOR_TIMEOUT, MONITOR_OK, MONITOR_ERROR, "
                                              "MONITOR_INVALID_VALUE]",
                                              sMonitorSvc_CBStop, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_SetRouterCallback",
                                              monitorEmptyText,
                                              "monitor_error:[MONITOR_TIMEOUT, MONITOR_OK, MONITOR_ERROR, "
                                              "MONITOR_INVALID_VALUE]",
                                              sMonitorSvc_CBSetRouterCallback, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_RemoveRouterCallback",
                                              monitorEmptyText,
                                              "monitor_error:[MONITOR_TIMEOUT, MONITOR_OK, MONITOR_ERROR, "
                                              "MONITOR_INVALID_VALUE]",
                                              sMonitorSvc_CBRemoveRouterCallback, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_SetConfig",
                                              "Name:[StartupLogmode, StartupTrigger, StartupFilter,\
                                                                   BufSize, BufMemory, FileName, FileSize, FileCount, Trigger,\
                                                                   TriggerPreBuf, TriggerPostBuf, Filter, Prefix_Timestamp], Value:STRING",
                                              "monitor_error:[MONITOR_TIMEOUT, MONITOR_OK, MONITOR_ERROR, "
                                              "MONITOR_INVALID_VALUE]",
                                              sMonitorSvc_CBSetConfig, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_GetConfig",
                                              "Name:[StartupLogmode, StartupTrigger, StartupFilter,\
                                                                   BufSize, BufMemory, FileName, FileSize, FileCount, Trigger,\
                                                                   TriggerPreBuf, TriggerPostBuf, Filter, Prefix_Timestamp]",
                                              "monitor_error:[MONITOR_TIMEOUT, MONITOR_OK, MONITOR_ERROR, MONITOR_INVALID_VALUE],\
                                                                   ResultValue:STRING",
                                              sMonitorSvc_CBGetConfig, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_SetMsgEvent",
                                              "mode:[MONITOR_MODE_SET, MONITOR_MODE_RESET, MONITOR_MODE_RESET_ALL],\
                                                                   msg_type:[MONITOR_MSG_CALL, MONITOR_MSG_RESP, MONITOR_MSG_ABRT,\
                                                                    MONITOR_MSG_EVNT, MONITOR_MSG_REGS, MONITOR_MSG_URGS, MONITOR_MSG_REGC,\
                                                                   MONITOR_MSG_URGC, MONITOR_MSG_REGA, MONITOR_MSG_URGA, MONITOR_MSG_REGF,\
                                                                   MONITOR_MSG_CNFG, MONITOR_MSG_SAVE, MONITOR_MSG_SHUT, MONITOR_MSG_STRT,\
                                                                   MONITOR_MSG_RSET, MONITOR_MSG_RACK, MONITOR_MSG_SETC, MONITOR_MSG_ERRO,\
                                                                   MONITOR_MSG_INFO], msg_addr:STRING, evnt_dest_addr:STRING",
                                              "monitor_error:[MONITOR_TIMEOUT, MONITOR_OK, MONITOR_ERROR, "
                                              "MONITOR_INVALID_VALUE]",
                                              sMonitorSvc_CBSetMsgEvent, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_ReInit",
                                              monitorEmptyText,
                                              "monitor_error:[MONITOR_TIMEOUT, MONITOR_OK, MONITOR_ERROR, "
                                              "MONITOR_INVALID_VALUE]",
                                              sMonitorSvc_CBReInit, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_StartLogToFile",
                                              "file_name:STRING,max_file_size:INT,main_id_name:STRING,"
                                              "sub_id_name:STRING,log_mode:[MONITOR_LOG_MODE_ALL,"
                                              "MONITOR_LOG_MODE_HEADER,MONITOR_LOG_MODE_DATA]",
                                              "monitor_error:[MONITOR_TIMEOUT,MONITOR_OK,MONITOR_ERROR,"
                                              "MONITOR_INVALID_VALUE]",
                                              sMonitorSvc_CBStartLogToFile, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_StopLogToFile",
                                              "file_name:STRING",
                                              "monitor_error:[MONITOR_TIMEOUT,MONITOR_OK,MONITOR_ERROR,"
                                              "MONITOR_INVALID_VALUE]",
                                              sMonitorSvc_CBStopLogToFile, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(m->disp, m->owner->name, "Monitor_DeleteLogToFile",
                                              "file_name:STRING",
                                              "monitor_error:[MONITOR_TIMEOUT,MONITOR_OK,MONITOR_ERROR,"
                                              "MONITOR_INVALID_VALUE]",
                                              sMonitorSvc_CBDeleteLogToFile, m) != 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcRegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
        ret = 1;
    }
    return ret;
}

int monitorSvcInit(MonitorSvc **out, void *disp, void *config, MonitorOwner *owner)
{
    int ret = 0;
    MonitorSvc *m = NULL;
    MonitorHandle *handle = NULL;

    sendErrors = 0;
    if (out == NULL || disp == NULL || config == NULL || owner == NULL) {
        ret = 1;
    } else if (SSSMonitor_GetMonitorHandle(&handle) != 0) {
        CDispatcher_SendError2Router(disp, msgGetHandle);
        ret = 1;
    } else if ((m = internStarRec_PAL_calloc(1, sizeof(MonitorSvc))) == NULL) {
        CDispatcher_SendError2Router(disp, msgNoMemory);
        ret = 1;
    } else {
        m->disp = disp;
        m->owner = owner;
        m->handle = handle;
        m->config = config;
        m->preBufferSize = 0;
        m->receiveThread = NULL;
        m->sendThread = NULL;
        m->readFileThread = NULL;
        m->queue = NULL;
        m->comStatus = 0;
        m->router = NULL;
        m->com = NULL;
        m->mutex44 = NULL;
        m->receiveFileEnable = 0;
        m->mutex48 = NULL;
        m->receiveEnable = 0;
        m->monitoringEnable = 0;
        m->a104 = 0;
        m->a108 = 0;
        m->mode = 0;
        m->headerEnable = 0;
        m->linefeedEnable = 0;
        m->fileHeaderEnable = 0;
        m->sema = NULL;
        m->receiving = 0;
        m->sending = 0;
        m->running = 0;
        m->list = NULL;
        m->mutex148 = NULL;
        m->a152 = 0;
        m->parser = NULL;
        m->fileIndex = 0;
        m->logFileCount = 0;
        m->fileCount = 0;
        m->logFileSize = 0;
        m->fileName = NULL;
        m->fileWritten = 0;
        m->fileOpen = 0;
        m->file = NULL;
        if (monitorSvcCheckDefValues(m, config, m->handle->config) != 0) {
            CDispatcher_SendError2Router(disp, "monitorSvcInit(): monitorSvcCheckDefValues() failed.");
            ret = 1;
        } else if (m->owner->vt == NULL || m->owner->vt->init == NULL || m->owner->vt->deInit == NULL
                   || m->owner->vt->start == NULL) {
            CDispatcher_SendError2Router(m->disp, "monitorSvcInit(): communication configuration incorrect");
            ret = 1;
        } else if (StarRec_PAL_ThreadInit(&m->receiveThread, "ReceiveThread", 3) != 0) {
            CDispatcher_SendError2Router(disp, "monitorSvcInit(): StarRec_PAL_ThreadInit() failed.");
            ret = 1;
        } else if (StarRec_PAL_ThreadInit(&m->sendThread, "SendThread", 3) != 0) {
            CDispatcher_SendError2Router(disp, "monitorSvcInit(): StarRec_PAL_ThreadInit() failed.");
            ret = 1;
        } else if (m->receiveFileEnable != 0 && (m->handle->flags & 1) != 0) {
            if (StarRec_PAL_ThreadInit(&m->readFileThread, "ReadFileThread", 3) != 0) {
                CDispatcher_SendError2Router(disp, "monitorSvcInit(): StarRec_PAL_ThreadInit() failed.");
                ret = 1;
            }
        }
        if (MsgQueue_Init(&m->queue, m->preBufferSize) != 0) {
            CDispatcher_SendError2Router(disp, "monitorSvcInit(): MsgQueue_Init() failed.");
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->mutex44) != 0) {
            CDispatcher_SendError2Router(m->disp, "monitorSvcInit(): StarRec_PAL_MutexInit failed");
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->mutex48) != 0) {
            CDispatcher_SendError2Router(m->disp, "monitorSvcInit(): StarRec_PAL_MutexInit failed");
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&m->sema, 0) != 0) {
            CDispatcher_SendError2Router(m->disp, "monitorSvcInit(): StarRec_PAL_SemaInit failed");
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->mutex148) != 0) {
            CDispatcher_SendError2Router(m->disp, "monitorSvcInit(): StarRec_PAL_MutexInit() failed");
            ret = 1;
        } else if (StarRec_LL_init(&m->list) != 0) {
            CDispatcher_SendError2Router(m->disp, "monitorSvcInit(): StarRec_LL_init() failed");
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->toFileMutex) != 0) {
            CDispatcher_SendError2Router(m->disp, "monitorSvcInit(): StarRec_PAL_MutexInit() failed");
            ret = 1;
        } else if (StarRec_LL_init(&m->toFile) != 0) {
            CDispatcher_SendError2Router(m->disp, "monitorSvcInit(): StarRec_LL_init() failed");
            ret = 1;
        } else if (GCFParse_Init(&m->parser) != 0) {
            CDispatcher_SendError2Router(m->disp, "monitorSvcInit(): GCFParse_Init() failed");
            ret = 1;
        } else if (sCDispatcher_GetRouterHandle(m->disp, &m->router) != 0) {
            CDispatcher_SendError2Router(disp, "monitorSvcInit(): CDispatcher_GetRouterHandle() failed.");
            ret = 1;
        } else if (monitorSvcRegisterCallbacks(m) != 0) {
            CDispatcher_SendError2Router(disp, "monitorSvcInit(): monitorSvcRegisterCallbacks() failed.");
            ret = 1;
        } else if (StarRec_PAL_ThreadCreate(m->receiveThread, sMonitorSvc_ReceiveThread, m) != 0) {
            CDispatcher_SendError2Router(disp, "monitorSvcInit(): StarRec_PAL_ThreadCreate() failed.");
            ret = 1;
        } else {
            m->receiving = 1;
            if (StarRec_PAL_SemaWait(m->sema) != 0) {
                CDispatcher_SendError2Router(m->disp, "monitorSvcInit(): StarRec_PAL_SemaWait failed");
                ret = 1;
            } else if (StarRec_PAL_ThreadCreate(m->sendThread, sMonitorSvc_SendThread, m) != 0) {
                CDispatcher_SendError2Router(disp, "monitorSvcInit(): StarRec_PAL_ThreadCreate() failed.");
                ret = 1;
            } else {
                m->sending = 1;
                if (m->receiveFileEnable != 0 && (m->handle->flags & 1) != 0) {
                    if (StarRec_PAL_ThreadCreate(m->readFileThread, sMonitorSvc_ReadFileThread, m) != 0) {
                        CDispatcher_SendError2Router(disp, "monitorSvcInit(): StarRec_PAL_ThreadCreate() failed.");
                        ret = 1;
                    } else {
                        m->running = 1;
                    }
                }
                *out = m;
                m->mode = m->handle->flags;
            }
        }
        if (ret != 0) {
            monitorSvcDeInit(&m);
        }
    }
    return ret;
}
