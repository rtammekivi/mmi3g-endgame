#include "scp.h"

typedef enum LogMode {
    LOG_MODE_ALL,
    LOG_MODE_DATA,
    LOG_MODE_HEADER
} LogMode;

typedef struct ToFileData {
    char *name;
    void *file;
    unsigned int left;
    int max;
    char *mainId;
    unsigned char *subId;
    LogMode mode;
} ToFileData;

typedef struct MonCom {
    int a0[5];
    int (*send)(struct MonCom *self, const char *buf, unsigned int len);
} MonCom;

typedef struct MonCfg {
    int a0[10];
    unsigned int flags;
} MonCfg;

typedef struct MonLogFile {
    unsigned int index;
    unsigned int written;
    void *file;
    int count;
    int size;
    unsigned int maxFiles;
    const char *name;
    int open;
} MonLogFile;

typedef struct MonitorSvc {
    void *disp;
    int a4[6];
    MonCom *com;
    int comStatus;
    void *router;
    int a40[4];
    MonLogFile log;
    int a88[2];
    int routerCb;
    int a100;
    void *stopResp;
    int a108;
    MonCfg *cfg;
    int writeHdr;
    int writeCrlf;
    int a124[5];
    void *msgEvntList;
    StarRec_PAL_Mutex msgEvntMutex;
    int notifyGcf;
    void *parser;
    void *toFile;
    StarRec_PAL_Mutex toFileMutex;
} MonitorSvc;

typedef struct MonitorMsg {
    int type;
    char *data;
    unsigned int dataLen;
    unsigned char *hdr;
    unsigned int hdrLen;
} MonitorMsg;

typedef struct GcfHeader {
    int type;
    int subtype;
    int a8;
    const char **src;
    const char **dst;
    const char *dstName;
} GcfHeader;

typedef struct MsgEvntElem {
    int type;
    int subtype;
    const char *name;
    void *target;
} MsgEvntElem;

extern const char monitorOk[] __attribute__((visibility("hidden")));
extern const char monitorErrorKey[] __attribute__((visibility("hidden")));
extern const char monitorFile[] __attribute__((visibility("hidden")));
extern const char monitorGcfPrefix[] __attribute__((visibility("hidden")));
extern const char monitorStopCmd[] __attribute__((visibility("hidden")));
extern const char monitorFcloseFailed[] __attribute__((visibility("hidden")));
extern const char monitorLogNameFormat[] __attribute__((visibility("hidden")));
extern const char monitorEmptyText[] __attribute__((visibility("hidden")));
extern int sendErrors __attribute__((visibility("hidden")));

int GCFRouter_SetMonitorCallback(void *router, void *cb, void *arg);
int sMonitorSvc_RouterCb(void *a, void *b) __asm__("FUN_000191dc");
int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret);
int sSSSMonitor_Receive(MonitorMsg **msg) __asm__("FUN_0001f12c");
int sSSSMonitor_FreeMsg(MonitorMsg **msg) __asm__("FUN_0001f2d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int StarRec_PAL_fclose(void *f);
int StarRec_PAL_fflush(void *f);
unsigned int StarRec_PAL_fwrite(const void *ptr, unsigned int size, unsigned int nmemb, void *f);
char *StarRec_PAL_strstr(const char *haystack, const char *needle);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...);
int StarRec_PAL_remove(const char *path);
int GCFStruct_AppendIdentFV(void *gcf, const char *key, const char *val);
int GCFStruct_AppendStringFV(void *gcf, const char *key, const char *val);
int GCFStruct_CreateEvnt(void *target, const char *name, void **evnt);
int GCFStruct_FreeGCFStruct(void *gcf);
int GCFParse_ParseHeader(void *parser, const char *data, GcfHeader **gcf);
int GCFParse_FreeGCFStruct(void *parser, GcfHeader *gcf);
int StarRec_LL_search(void *list, ToFileData **item, const char *key, int (*cmp)(ToFileData *, const char *));
int StarRec_LL_searchNext(void *list, ToFileData **item, const char *key, int (*cmp)(ToFileData *, const char *));
int StarRec_LL_isEmpty(void *list, int *empty);
int StarRec_LL_getFirst(void *list, MsgEvntElem **elem);
int StarRec_LL_getNext(void *list, MsgEvntElem **elem);
int sMonitorSvc_ToFileMainIdCmp(ToFileData *data, const char *name) __asm__("FUN_0001890c")
    __attribute__((visibility("hidden")));
int sMonitorSvc_ToFileCloseElem(MonitorSvc *m, ToFileData **pp) __asm__("FUN_00018c04");
int monitorSvcOpenLogFile(MonitorSvc *m, MonLogFile *f) __asm__("FUN_000194d8");

int sMonitorSvc_SendThread(void *arg) __asm__("FUN_0001cd04") __attribute__((visibility("hidden")));

static __inline__ __attribute__((always_inline)) int sMonitorSvc_ToFileWrite(MonitorSvc *m, MonitorMsg *msg,
                                                                             ToFileData *data)
{
    int ret = 0;
    int writeHdr = 0;
    int writeData = 0;
    int writeCrlf = 0;
    int closeFile = 0;
    unsigned int n;

    if (m == NULL) {
        CDC_ThrowMsg(NULL, "sMonitorSvc_ToFileWrite(): invalid parameter \"pMonitor\".", monitorFile, 2714, 1, 1);
        ret = 1;
    } else if (msg == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileWrite(): invalid parameter \"pMonitorMsg\".", monitorFile, 2720, 1, 1);
        ret = 1;
    } else if (data == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileWrite(): invalid parameter \"pToFileData\".", monitorFile, 2726, 1, 1);
        ret = 1;
    } else {
        switch (data->mode) {
        case LOG_MODE_ALL:
            if (data->max != -1 && msg->hdrLen + msg->dataLen + 2 > data->left) {
                closeFile = 1;
            }
            if (closeFile == 0) {
                writeHdr = 1;
                writeData = 1;
                writeCrlf = 1;
            }
            break;
        case LOG_MODE_DATA:
            if (data->max != -1 && msg->dataLen > data->left) {
                closeFile = 1;
            }
            if (closeFile == 0) {
                writeData = 1;
            }
            break;
        case LOG_MODE_HEADER:
            if (data->max != -1 && msg->hdrLen + 2 > data->left) {
                closeFile = 1;
            }
            if (closeFile == 0) {
                writeHdr = 1;
                writeCrlf = 1;
            }
            break;
        default:
            CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileWrite(): invalid logging mode set.", monitorFile, 2807, 1, 1);
            ret = 1;
            break;
        }
        if (writeHdr == 1) {
            n = StarRec_PAL_fwrite(msg->hdr, 1, msg->hdrLen, data->file);
            if (n != msg->hdrLen) {
                CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileWrite(): StarRec_PAL_fwrite() failed.", monitorFile, 2827, 1,
                             1);
                ret = 1;
            } else if (data->max != -1) {
                data->left -= n;
            }
        }
        if (ret == 0 && writeData == 1) {
            n = StarRec_PAL_fwrite(msg->data, 1, msg->dataLen, data->file);
            if (n != msg->dataLen) {
                CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileWrite(): StarRec_PAL_fwrite() failed.", monitorFile, 2858, 1,
                             1);
                ret = 1;
            } else if (data->max != -1) {
                data->left -= n;
            }
        }
        if (ret == 0 && writeCrlf == 1) {
            n = StarRec_PAL_fwrite("\r\n", 1, 2, data->file);
            if (n != 2) {
                CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileWrite(): StarRec_PAL_fwrite() failed.", monitorFile, 2886, 1,
                             1);
                ret = 1;
            } else if (data->max != -1) {
                data->left -= 2;
            }
        }
        if (ret == 0 && closeFile == 1) {
            ret = sMonitorSvc_ToFileCloseElem(m, &data);
            if (ret != 0) {
                CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileWrite(): sMonitorSvc_ToFileCloseElem() failed.", monitorFile,
                             2911, 1, 1);
            } else {
                CDC_ThrowMsg(m->disp, "Maximum size of logging file reached -> logging file closed.", monitorFile, 2916,
                             0, 0);
            }
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int sMonitorSvc_ToFileLog(MonitorSvc *m, MonitorMsg *msg)
{
    int ret = 0;
    int rc;
    int first = 1;
    ToFileData *item = NULL;
    int match = 0;
    const char *mainId;
    const char *subId;

    if (m == NULL) {
        CDC_ThrowMsg(NULL, "sMonitorSvc_ToFileLog(): invalid parameter \"pMonitor\".", monitorFile, 2544, 1, 1);
        ret = 1;
    } else if (msg == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileLog(): invalid parameter \"pMonitorMsg\".", monitorFile, 2550, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(m->toFileMutex) != 0) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileLog(): StarRec_PAL_MutexWait() failed.", monitorFile, 2559, 1, 1);
        ret = 1;
    } else {
        mainId = (const char *)msg->hdr + 1;
        subId = (const char *)msg->hdr + 12;
        do {
            if (first == 1) {
                first = 0;
                rc = StarRec_LL_search(m->toFile, &item, mainId, sMonitorSvc_ToFileMainIdCmp);
                if (rc != 0 && rc != 3) {
                    CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileLog(): StarRec_LL_getFirst() failed.", monitorFile, 2585,
                                 1, 1);
                    ret = 1;
                }
            } else {
                rc = StarRec_LL_searchNext(m->toFile, &item, mainId, sMonitorSvc_ToFileMainIdCmp);
                if (rc != 0 && rc != 3) {
                    CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileLog(): StarRec_LL_getFirst() failed.", monitorFile, 2599,
                                 1, 1);
                    ret = 1;
                }
            }
            if (rc == 0 && ret == 0 && item != NULL) {
                if (*item->subId != '\0') {
                    if (StarRec_PAL_strstr(subId, (const char *)item->subId) != NULL) {
                        match = 1;
                    }
                } else {
                    match = 1;
                }
                if (match == 1) {
                    match = 0;
                    ret = sMonitorSvc_ToFileWrite(m, msg, item);
                    if (ret != 0) {
                        CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileLog(): StarRec_LL_getFirst() failed.", monitorFile,
                                     2643, 1, 1);
                    }
                }
            }
        } while (rc != 3 && ret == 0);
        if (StarRec_PAL_MutexSignal(m->toFileMutex) != 0) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileLog(): StarRec_PAL_MutexSignal() failed.", monitorFile, 2654, 1,
                         1);
            ret = 1;
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int monitorSvcLogToCom(MonitorSvc *m, MonitorMsg *msg)
{
    int ret = 0;
    char crlf[3] = "\r\n";

    if (m == NULL || msg == NULL) {
        ret = 1;
    } else if (m->comStatus == 3) {
        if (m->writeHdr != 0) {
            if (m->com->send(m->com, (const char *)msg->hdr, msg->hdrLen) != 0) {
                CDispatcher_SendError2Router(m->disp, "monitorSvcLogToCom(): comSend() failed.");
                ret = 1;
            }
        }
        if (ret == 0) {
            if (msg->dataLen != 0) {
                if (m->com->send(m->com, msg->data, msg->dataLen) != 0) {
                    CDispatcher_SendError2Router(m->disp, "monitorSvcLogToCom(): comSend() failed.");
                    ret = 1;
                }
            }
        }
        if (ret == 0) {
            if (m->writeCrlf != 0) {
                if (m->com->send(m->com, crlf, 2) != 0) {
                    CDispatcher_SendError2Router(m->disp, "monitorSvcLogToCom(): comSend() failed.");
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int monitorSvcDeleteLogFiles(MonitorSvc *m, MonLogFile *f)
{
    int rc = 0;
    int ret = 0;
    char path[256];
    char num[8];

    if (m == NULL || f == NULL) {
        ret = 1;
    } else if (StarRec_PAL_strlen(f->name) > 248u) {
        CDispatcher_SendError2Router(m->disp, "monitorSvcDeleteLogFiles(): invalid filename.");
        ret = 1;
    } else {
        f->index = 0;
        do {
            if (StarRec_PAL_strcpy(path, f->name) == NULL) {
                CDispatcher_SendError2Router(m->disp, "monitorSvcDeleteLogFiles(): gcf_strcpy() failed.");
                ret = 1;
            } else if (StarRec_PAL_sprintf(num, monitorLogNameFormat, f->index) < 0) {
                CDispatcher_SendError2Router(m->disp, "monitorSvcDeleteLogFiles(): StarRec_PAL_sprintf() failed.");
                ret = 1;
            } else if (StarRec_PAL_strcat(path, num) == NULL) {
                CDispatcher_SendError2Router(m->disp, "monitorSvcDeleteLogFiles(): gcf_strcat() failed.");
                ret = 1;
            } else {
                rc = StarRec_PAL_remove(path);
            }
            f->index++;
        } while (rc == 0);
        f->index = 0;
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int monitorSvcLogToFile(MonitorSvc *m, MonitorMsg *msg)
{
    int ret = 0;
    MonLogFile *f;

    if (m == NULL || msg == NULL) {
        ret = 1;
    } else {
        f = &m->log;
        if (f->count == 0) {
            if (f->size != -1) {
                if (monitorSvcDeleteLogFiles(m, f) != 0) {
                    CDispatcher_SendError2Router(m->disp, "monitorSvcLogToFile(): monitorSvcDeleteLogFiles() failed.");
                    ret = 1;
                }
            }
            if (ret == 0) {
                if (monitorSvcOpenLogFile(m, f) != 0) {
                    CDispatcher_SendError2Router(m->disp, "monitorSvcLogToFile(): monitorSvcOpenLogFile() failed.");
                    ret = 1;
                }
            }
        } else if (f->open == 0) {
            f->index++;
            if (f->index >= f->maxFiles) {
                f->index = 0;
            }
            if (monitorSvcOpenLogFile(m, f) != 0) {
                CDispatcher_SendError2Router(m->disp, "monitorSvcLogToFile(): monitorSvcOpenLogFile() failed.");
                ret = 1;
            }
        }
        if (f->size != -1) {
            if ((f->written + msg->hdrLen + msg->dataLen + 2 > (unsigned int)f->size) && ret == 0) {
                if (StarRec_PAL_fclose(f->file) != 0) {
                    CDispatcher_SendError2Router(m->disp, "monitorSvcLogToFile(): StarRec_PAL_fclose() failed.");
                    ret = 1;
                } else {
                    f->open = 0;
                    f->index++;
                    if (f->index >= f->maxFiles) {
                        f->index = 0;
                    }
                    if (monitorSvcOpenLogFile(m, f) != 0) {
                        CDispatcher_SendError2Router(m->disp, "monitorSvcLogToFile(): monitorSvcOpenLogFile() failed.");
                        ret = 1;
                    }
                }
            }
        }
        if (ret == 0) {
            if (m->writeHdr != 0) {
                if (msg->hdrLen != StarRec_PAL_fwrite(msg->hdr, 1, msg->hdrLen, f->file)) {
                    if (sendErrors < 10) {
                        sendErrors++;
                        CDispatcher_SendError2Router(m->disp, "monitorSvcLogToFile(): StarRec_PAL_fwrite() failed.");
                    }
                    ret = 1;
                }
            }
            if (ret == 0) {
                if (msg->dataLen != 0) {
                    if (msg->dataLen != StarRec_PAL_fwrite(msg->data, 1, msg->dataLen, f->file)) {
                        if (sendErrors < 10) {
                            sendErrors++;
                            CDispatcher_SendError2Router(m->disp,
                                                         "monitorSvcLogToFile(): StarRec_PAL_fwrite() failed.");
                        }
                        ret = 1;
                    }
                }
                if (ret == 0) {
                    if (m->writeCrlf != 0) {
                        if (StarRec_PAL_fwrite("\r\n", 1, 2, f->file) != 2) {
                            if (sendErrors < 10) {
                                sendErrors++;
                                CDispatcher_SendError2Router(m->disp,
                                                             "monitorSvcLogToFile(): StarRec_PAL_fwrite() failed.");
                            }
                            ret = 1;
                        }
                    }
                    if (ret == 0) {
                        if (StarRec_PAL_fflush(f->file) != 0) {
                            if (sendErrors < 10) {
                                sendErrors++;
                                CDispatcher_SendError2Router(m->disp,
                                                             "monitorSvcLogToFile(): StarRec_PAL_fflush() failed.");
                            }
                            ret = 1;
                        } else {
                            f->written += msg->hdrLen + msg->dataLen + 2;
                        }
                    }
                }
            }
            ret = (ret == 1);
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int monitorSvcSendNotifyGCFMsgEvent(MonitorSvc *m, MonitorMsg *msg)
{
    GcfHeader *gcf;
    int isEmpty;
    MsgEvntElem *elem;
    void *evnt;
    int match;
    int ret;

    elem = NULL;
    gcf = NULL;
    ret = 1;
    evnt = NULL;
    isEmpty = 0;
    match = 0;

    if (m == NULL || m->disp == NULL) {
        ret = 0;
    } else if (m->msgEvntMutex == NULL) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcSendNotifyGCFMsgEvent(): invalid parameter pHandle->pLLMsgEvntAccessMutex.");
        ret = 0;
    } else if (m->msgEvntList == NULL) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcSendNotifyGCFMsgEvent(): invalid parameter pHandle->pLLMsgEvnt.");
        ret = 0;
    } else if (m->parser == NULL) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcSendNotifyGCFMsgEvent(): invalid parameter pHandle->pGCFParser.");
        ret = 0;
    } else if (msg == NULL) {
        CDispatcher_SendError2Router(m->disp, "monitorSvcSendNotifyGCFMsgEvent(): invalid parameter pMsg.");
        ret = 0;
    } else if (msg->data == NULL) {
        CDispatcher_SendError2Router(m->disp, "monitorSvcSendNotifyGCFMsgEvent(): invalid parameter pMsg->pData.");
        ret = 0;
    } else if (msg->dataLen == 0) {
        CDispatcher_SendError2Router(m->disp,
                                     "monitorSvcSendNotifyGCFMsgEvent(): invalid parameter pMsg->u32DataLength.");
        ret = 0;
    } else if (GCFParse_ParseHeader(m->parser, msg->data, &gcf) != 0) {
        CDispatcher_SendError2Router(m->disp, "monitorSvcSendNotifyGCFMsgEvent(): GCFParse_Parse() failed.");
        ret = 0;
    } else {
        if (StarRec_PAL_MutexWait(m->msgEvntMutex) != 0) {
            CDispatcher_SendError2Router(m->disp,
                                         "monitorSvcSendNotifyGCFMsgEvent(): StarRec_PAL_MutexWait() failed.");
            ret = 0;
        } else {
            if (StarRec_LL_isEmpty(m->msgEvntList, &isEmpty) != 0) {
                CDispatcher_SendError2Router(m->disp,
                                             "monitorSvcSendNotifyGCFMsgEvent(): StarRec_LL_isEmpty() failed.");
                ret = 0;
            } else if (isEmpty == 0) {
                if (StarRec_LL_getFirst(m->msgEvntList, &elem) != 0) {
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcSendNotifyGCFMsgEvent(): StarRec_LL_getFirst() failed.");
                    ret = 0;
                } else {
                    while (elem != NULL) {
                        if (gcf->type == elem->type && gcf->subtype == elem->subtype) {
                            if (gcf->type == 2) {
                                if (gcf->src != NULL) {
                                    if (*gcf->src != NULL) {
                                        if (StarRec_PAL_strcmp(*gcf->src, elem->name) == 0) {
                                            match = 1;
                                        }
                                    } else {
                                        CDispatcher_SendError2Router(
                                            m->disp,
                                            "monitorSvcSendNotifyGCFMsgEvent(): invalid source address name in GCF RESP message.");
                                        ret = 0;
                                    }
                                } else {
                                    CDispatcher_SendError2Router(
                                        m->disp,
                                        "monitorSvcSendNotifyGCFMsgEvent(): no source address found in GCF RESP message.");
                                    ret = 0;
                                }
                            } else if (gcf->dst != NULL) {
                                if (StarRec_PAL_strcmp(*gcf->dst, elem->name) == 0) {
                                    match = 1;
                                }
                            } else if (StarRec_PAL_strcmp(gcf->dstName, elem->name) == 0 ||
                                       StarRec_PAL_strcmp(monitorEmptyText, elem->name) == 0) {
                                match = 1;
                            } else if (elem->subtype == 12 && StarRec_PAL_strcmp("*", gcf->dstName) == 0) {
                                match = 1;
                            }
                        }
                        if (match == 1) {
                            match = 0;
                            if (GCFStruct_CreateEvnt(elem->target, "MonitorMsg", &evnt) != 0) {
                                CDispatcher_SendError2Router(
                                    m->disp, "monitorSvcSendNotifyGCFMsgEvent(): GCFStruct_CreateEvnt() failed.");
                                ret = 0;
                            } else if (GCFStruct_AppendStringFV(evnt, "msg", msg->data) != 0) {
                                CDispatcher_SendError2Router(
                                    m->disp, "monitorSvcSendNotifyGCFMsgEvent(): GCFStruct_AppendStringFV() failed.");
                                ret = 0;
                            } else if (CDispatcher_SendGCFStruct2Router(m->disp, evnt) != 0) {
                                CDispatcher_SendError2Router(
                                    m->disp,
                                    "monitorSvcSendNotifyGCFMsgEvent(): CDispatcher_SendGCFStruct2Router() failed.");
                                ret = 0;
                            } else {
                                evnt = NULL;
                            }
                            if (evnt != NULL) {
                                if (GCFStruct_FreeGCFStruct(evnt) != 0) {
                                    CDispatcher_SendError2Router(
                                        m->disp,
                                        "monitorSvcSendNotifyGCFMsgEvent(): GCFStruct_FreeGCFStruct() failed.");
                                    ret = 0;
                                }
                                evnt = NULL;
                            }
                        }
                        elem = NULL;
                        if (ret != 0) {
                            int rc = StarRec_LL_getNext(m->msgEvntList, &elem);
                            if (rc != 0 && rc != 3) {
                                CDispatcher_SendError2Router(
                                    m->disp, "monitorSvcSendNotifyGCFMsgEvent(): StarRec_LL_getNext() failed.");
                                ret = 0;
                                elem = NULL;
                            }
                        }
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(m->msgEvntMutex) != 0) {
                CDispatcher_SendError2Router(m->disp,
                                             "monitorSvcSendNotifyGCFMsgEvent(): StarRec_PAL_MutexSignal() failed.");
            }
        }
        if (GCFParse_FreeGCFStruct(m->parser, gcf) != 0) {
            CDispatcher_SendError2Router(m->disp,
                                         "monitorSvcSendNotifyGCFMsgEvent(): GCFParse_FreeGCFStruct() failed.");
        }
    }
    return ret;
}

int sMonitorSvc_SendThread(void *arg)
{
    MonitorSvc *m;
    MonitorMsg *msg = NULL;
    int ret = 0;
    const unsigned char *gcfPrefix = (const unsigned char *)monitorGcfPrefix;
    const char *result = monitorOk;

    if (arg == NULL) {
        ret = 1;
    } else {
        m = (MonitorSvc *)arg;
        if (m->routerCb != 0) {
            if (GCFRouter_SetMonitorCallback(m->router, sMonitorSvc_RouterCb, m) != 0) {
                CDispatcher_SendError2Router(m->disp, "sendThread(): CDispatcher_SetMonitorCallback() failed.");
                ret = 1;
            }
        }
        do {
            if (sSSSMonitor_Receive(&msg) == 0) {
                if (msg != NULL) {
                    if (msg->hdr == NULL || msg->hdrLen == 0) {
                        CDispatcher_SendError2Router(m->disp, "sendThread(): Invalid message received.");
                        ret = 1;
                    } else {
                        switch (msg->type) {
                        case 0:
                            if (StarRec_PAL_strncmp((const char *)msg->hdr + 1, monitorStopCmd, 4) == 0) {
                                if (m->log.open != 0) {
                                    if (StarRec_PAL_fclose(m->log.file) != 0) {
                                        CDispatcher_SendError2Router(m->disp, monitorFcloseFailed);
                                        GCFStruct_FreeGCFStruct(m->stopResp);
                                        ret = 1;
                                    } else {
                                        m->log.open = 0;
                                    }
                                }
                                if (ret == 0) {
                                    m->cfg->flags = 0;
                                    if (GCFStruct_AppendIdentFV(m->stopResp, monitorErrorKey, result) != 0) {
                                        CDispatcher_SendError2Router(m->disp,
                                                                     "sendThread(): GCFStruct_AppendIdentFV() failed.");
                                        GCFStruct_FreeGCFStruct(m->stopResp);
                                        ret = 1;
                                    } else if (CDispatcher_SendGCFStruct2Router(m->disp, m->stopResp) != 0) {
                                        CDispatcher_SendError2Router(
                                            m->disp, "sendThread(): CDispatcher_SendGCFStruct2Router() failed.");
                                        GCFStruct_FreeGCFStruct(m->stopResp);
                                        ret = 1;
                                    }
                                }
                                m->stopResp = NULL;
                                break;
                            } else if (StarRec_PAL_strncmp((const char *)msg->hdr + 1, "LOST", 4) != 0) {
                                CDispatcher_SendError2Router(m->disp, "sendThread(): Invalid message received.");
                                ret = 1;
                                break;
                            }
                        case 1:
                            if (sMonitorSvc_ToFileLog(m, msg) != 0) {
                                CDC_ThrowMsg(m->disp, "sMonitorSvc_CBStopLogToFile(): sMonitorSvc_ToFileLog() failed.",
                                             monitorFile, 3708, 1, 1);
                                ret = 1;
                            }
                            if (m->cfg->flags & 2) {
                                if (monitorSvcLogToCom(m, msg) != 0) {
                                    CDispatcher_SendError2Router(m->disp, "sendThread(): monitorSvcLogToCom() failed.");
                                    ret = 1;
                                }
                            }
                            if (m->cfg->flags & 1) {
                                if (monitorSvcLogToFile(m, msg) != 0) {
                                    if (sendErrors < 10) {
                                        sendErrors++;
                                        CDispatcher_SendError2Router(m->disp,
                                                                     "sendThread(): monitorSvcLogToFile() failed.");
                                    }
                                    ret = 1;
                                }
                            }
                            if (m->notifyGcf == 1 && msg->hdr[1] == gcfPrefix[0] && msg->hdr[2] == gcfPrefix[1] &&
                                msg->hdr[3] == gcfPrefix[2] && msg->hdr[4] == gcfPrefix[3]) {
                                if (monitorSvcSendNotifyGCFMsgEvent(m, msg) != 1) {
                                    CDispatcher_SendError2Router(
                                        m->disp, "sendThread(): monitorSvcSendNotifyGCFMsgEvent() failed.");
                                    ret = 1;
                                }
                            }
                            break;
                        default:
                            CDispatcher_SendError2Router(m->disp, "sendThread(): Invalid message received.");
                            ret = 1;
                            break;
                        }
                    }
                    if (sSSSMonitor_FreeMsg(&msg) != 0) {
                        CDispatcher_SendError2Router(m->disp, "sendThread(): sssMonitorFreeMessage() failed.");
                        ret = 1;
                    }
                }
            } else {
                CDispatcher_SendError2Router(m->disp, "sendThread(): SSSMonitorGetQueueMsg() failed.");
                ret = 1;
            }
        } while (m->comStatus != 4);
        if (m->log.open != 0) {
            if (StarRec_PAL_fclose(m->log.file) != 0) {
                CDispatcher_SendError2Router(m->disp, monitorFcloseFailed);
                ret = 1;
            } else {
                m->log.open = 0;
            }
        }
    }
    return ret;
}
