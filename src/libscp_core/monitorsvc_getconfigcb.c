#include "scp.h"

typedef struct MonitorCfg {
    char pad[20];
    void *config;
    int bufSize;
    int bufMemory;
    int prefixTimestamp;
    unsigned int logMode;
    unsigned int flags;
} MonitorCfg;

typedef struct MonitorOwner {
    const char *section;
} MonitorOwner;

typedef struct MonitorSvc {
    void *disp;
    MonitorOwner *owner;
    char pad[60];
    int fileIndex;
    int fileSize;
    int fileCount;
    char *fileName;
    char pad2[28];
    MonitorCfg *cfg;
} MonitorSvc;

extern const char monitorOk[] __asm__("d_00043f08") __attribute__((visibility("hidden")));
extern const char monitorError[] __asm__("d_00043fcc") __attribute__((visibility("hidden")));
extern const char monitorErrorKey[] __asm__("d_00043fdc") __attribute__((visibility("hidden")));
extern const char monitorInvalidValue[] __asm__("d_00045ba0") __attribute__((visibility("hidden")));
extern const char monitorKeyLogFileSize[] __attribute__((visibility("hidden")));
extern const char monitorKeyLogFileCount[] __attribute__((visibility("hidden")));
extern const char monitorKeyLogFileName[] __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetIdentifier(void *gcf, const char *name, const char **out);
int GCFStruct_GetString(void *gcf, const char *name, const char **out);
int ConfigMgr_SetValueIntegerList(void *c, const char *section, const char *key, int *values, unsigned int count);
int ConfigMgr_SetValueString(void *c, const char *section, const char *key, const char *value);
int ConfigMgr_StoreFile(void *c, const char *file, const char *section, const char *key);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_sscanf(const char *in, const char *fmt, ...);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
int monitorSvcSendFVResp(MonitorSvc *s, void *msg, const char *ident, const char *value, const char *strIdent,
                         const char *strValue) __asm__("FUN_0001afb0");
int StarRec_PAL_sprintf(char *out, const char *fmt, ...);
int monitorGetConfigCb(MonitorSvc *s, int *msg) __asm__("FUN_0001bc00");
int monitorSetConfigCb(MonitorSvc *s, int *msg) __asm__("FUN_0001bfac");

static const char resultValue[];
static const char msgInvalid[];
static const char msgInvalidType[];
static const char keyName[];
static const char msgGetIdentifier[];
static const char keyStartupLogmode[];
static const char logToNone[];
extern const char logToFile[] __attribute__((visibility("hidden")));
extern const char logToCom[] __attribute__((visibility("hidden")));
extern const char logToBoth[] __attribute__((visibility("hidden")));
static const char keyBufSize[];
static const char numberFormat[];
static const char msgSprintf[];
static const char keyBufMemory[];
static const char keyPrefixTimestamp[];
static const char valueNo[];
static const char valueYes[];
static const char keyFileName[];
static const char keyFileSize[];
static const char keyFileCount[];
static const char keyStartupTrigger[];
static const char keyStartupFilter[];
static const char keyTrigger[];
static const char keyFilter[];
static const char keyTriggerPreBuf[];
static const char keyTriggerPostBuf[];
static const char msgSendFVResp[];

static const char msgSetInvalid[];
static const char msgSetInvalidType[];
static const char msgSetGetName[];
static const char keyValue[];
static const char msgSetGetValue[];
extern const char logMode[] __attribute__((visibility("hidden")));
static const char msgSetIntegerList[];
static const char configFile[];
static const char msgSetStoreFile[];
static const char keyMessageBufferSize[];
static const char keyMessageBufferMemory[];
static const char keyTimestampEnable[];
static const char msgSetCalloc[];
static const char msgSetCopy[];
static const char msgSetString[];
static const char msgSetSendFVResp[];

int monitorGetConfigCb(MonitorSvc *s, int *msg)
{
    int ret = 0;
    const char *name = NULL;
    const char *status = monitorOk;
    const char *value = NULL;
    const char *resultKey = resultValue;
    char buf[11] = "";

    if (s == NULL) {
        ret = 1;
    } else {
        if (msg == NULL) {
            CDispatcher_SendError2Router(s->disp, msgInvalid);
            ret = 1;
        } else if (*msg != 1) {
            CDispatcher_SendError2Router(s->disp, msgInvalidType);
            ret = 1;
        } else if (GCFStruct_GetIdentifier(msg, keyName, &name) != 0) {
            CDispatcher_SendError2Router(s->disp, msgGetIdentifier);
            status = monitorError;
        } else if (StarRec_PAL_strcmp(name, keyStartupLogmode) == 0) {
            switch (s->cfg->logMode) {
            case 0:
                value = logToNone;
                break;
            case 1:
                value = logToFile;
                break;
            case 2:
                value = logToCom;
                break;
            case 3:
                value = logToBoth;
                break;
            default:
                status = monitorError;
                break;
            }
        } else if (StarRec_PAL_strcmp(name, keyBufSize) == 0) {
            if (StarRec_PAL_sprintf(buf, numberFormat, s->cfg->bufSize) < 0) {
                CDispatcher_SendError2Router(s->disp, msgSprintf);
                ret = 1;
            } else {
                value = buf;
            }
        } else if (StarRec_PAL_strcmp(name, keyBufMemory) == 0) {
            if (StarRec_PAL_sprintf(buf, numberFormat, s->cfg->bufMemory) < 0) {
                CDispatcher_SendError2Router(s->disp, msgSprintf);
                ret = 1;
            } else {
                value = buf;
            }
        } else if (StarRec_PAL_strcmp(name, keyPrefixTimestamp) == 0) {
            switch (s->cfg->prefixTimestamp) {
            case 0:
                value = valueNo;
                break;
            case 1:
                value = valueYes;
                break;
            default:
                status = monitorError;
                resultKey = NULL;
                break;
            }
        } else if (StarRec_PAL_strcmp(name, keyFileName) == 0) {
            value = s->fileName;
        } else if (StarRec_PAL_strcmp(name, keyFileSize) == 0) {
            if (StarRec_PAL_sprintf(buf, numberFormat, s->fileSize) < 0) {
                CDispatcher_SendError2Router(s->disp, msgSprintf);
                ret = 1;
            } else {
                value = buf;
            }
        } else if (StarRec_PAL_strcmp(name, keyFileCount) == 0) {
            if (StarRec_PAL_sprintf(buf, numberFormat, s->fileCount) < 0) {
                CDispatcher_SendError2Router(s->disp, msgSprintf);
                ret = 1;
            } else {
                value = buf;
            }
        } else if (StarRec_PAL_strcmp(name, keyStartupTrigger) == 0) {
            status = monitorInvalidValue;
            resultKey = NULL;
        } else if (StarRec_PAL_strcmp(name, keyStartupFilter) == 0) {
            status = monitorInvalidValue;
            resultKey = NULL;
        } else if (StarRec_PAL_strcmp(name, keyTrigger) == 0) {
            status = monitorInvalidValue;
            resultKey = NULL;
        } else if (StarRec_PAL_strcmp(name, keyFilter) == 0) {
            status = monitorInvalidValue;
            resultKey = NULL;
        } else if (StarRec_PAL_strcmp(name, keyTriggerPreBuf) == 0) {
            status = monitorInvalidValue;
            resultKey = NULL;
        } else if (StarRec_PAL_strcmp(name, keyTriggerPostBuf) == 0) {
            status = monitorInvalidValue;
            resultKey = NULL;
        } else {
            status = monitorInvalidValue;
            resultKey = NULL;
        }
        if (ret == 0 && monitorSvcSendFVResp(s, msg, monitorErrorKey, status, resultKey, value) != 0) {
            CDispatcher_SendError2Router(s->disp, msgSendFVResp);
            ret = 1;
        }
    }
    return ret;
}

int monitorSetConfigCb(MonitorSvc *s, int *msg)
{
    int ret = 0;
    const char *status = monitorOk;
    const char *name = NULL;
    const char *value = NULL;
    int num = 0;
    MonitorSvc *d;
    unsigned int busy;
    char *p;

    if (s == NULL) {
        ret = 1;
    } else {
        if (d = s, msg == NULL) {
            CDispatcher_SendError2Router(s->disp, msgSetInvalid);
            ret = 1;
        } else if (*msg != 1) {
            CDispatcher_SendError2Router(s->disp, msgSetInvalidType);
            ret = 1;
        } else if (GCFStruct_GetIdentifier(msg, keyName, &name) != 0) {
            CDispatcher_SendError2Router(d->disp, msgSetGetName);
            status = monitorError;
        } else if (GCFStruct_GetString(msg, keyValue, &value) != 0) {
            CDispatcher_SendError2Router(d->disp, msgSetGetValue);
            status = monitorError;
        } else if (StarRec_PAL_strcmp(name, keyStartupLogmode) == 0) {
            if (StarRec_PAL_strcmp(value, logToNone) == 0) {
                d->cfg->logMode = 0;
            } else if (StarRec_PAL_strcmp(value, logToFile) == 0) {
                d->cfg->logMode = 1;
            } else if (StarRec_PAL_strcmp(value, logToCom) == 0) {
                d->cfg->logMode = 2;
            } else if (StarRec_PAL_strcmp(value, logToBoth) == 0) {
                d->cfg->logMode = 3;
            } else {
                status = monitorInvalidValue;
            }
            if (StarRec_PAL_strcmp(monitorOk, status) == 0) {
                if (ConfigMgr_SetValueIntegerList(d->cfg->config, d->owner->section, logMode,
                                                  (int *)&d->cfg->logMode, 1) != 0) {
                    CDispatcher_SendError2Router(d->disp,
                                                 msgSetIntegerList);
                    ret = 1;
                } else if (ConfigMgr_StoreFile(d->cfg->config, configFile, d->owner->section, logMode) != 0) {
                    CDispatcher_SendError2Router(d->disp, msgSetStoreFile);
                    ret = 1;
                }
            }
        } else if (StarRec_PAL_strcmp(name, keyBufSize) == 0) {
            if (StarRec_PAL_sscanf(value, numberFormat, &num) == -1) {
                status = monitorInvalidValue;
            } else if (num < 3 || num > 1000) {
                status = monitorInvalidValue;
            } else if (ConfigMgr_SetValueIntegerList(d->cfg->config, d->owner->section, keyMessageBufferSize, &num,
                                                     1) != 0) {
                CDispatcher_SendError2Router(d->disp, msgSetIntegerList);
                ret = 1;
            } else if (ConfigMgr_StoreFile(d->cfg->config, configFile, d->owner->section, keyMessageBufferSize) !=
                       0) {
                CDispatcher_SendError2Router(d->disp, msgSetStoreFile);
                ret = 1;
            }
        } else if (StarRec_PAL_strcmp(name, keyBufMemory) == 0) {
            if (StarRec_PAL_sscanf(value, numberFormat, &num) == -1) {
                status = monitorInvalidValue;
            } else if (num < 1024 || num > 512000) {
                status = monitorInvalidValue;
            } else if (ConfigMgr_SetValueIntegerList(d->cfg->config, d->owner->section, keyMessageBufferMemory, &num,
                                                     1) != 0) {
                CDispatcher_SendError2Router(d->disp, msgSetIntegerList);
                ret = 1;
            } else if (ConfigMgr_StoreFile(d->cfg->config, configFile, d->owner->section, keyMessageBufferMemory) !=
                       0) {
                CDispatcher_SendError2Router(d->disp, msgSetStoreFile);
                ret = 1;
            }
        } else if (StarRec_PAL_strcmp(name, keyPrefixTimestamp) == 0) {
            if (StarRec_PAL_strcmp(value, valueNo) == 0) {
                d->cfg->prefixTimestamp = 0;
            } else if (StarRec_PAL_strcmp(value, valueYes) == 0) {
                d->cfg->prefixTimestamp = 1;
            } else {
                status = monitorInvalidValue;
            }
            if (status == monitorOk) {
                if (ConfigMgr_SetValueIntegerList(d->cfg->config, d->owner->section, keyTimestampEnable,
                                                  &d->cfg->prefixTimestamp, 1) != 0) {
                    CDispatcher_SendError2Router(d->disp,
                                                 msgSetIntegerList);
                    ret = 1;
                } else if (ConfigMgr_StoreFile(d->cfg->config, configFile, d->owner->section, keyTimestampEnable) !=
                           0) {
                    CDispatcher_SendError2Router(d->disp, msgSetStoreFile);
                    ret = 1;
                }
            }
        } else if (StarRec_PAL_strcmp(name, keyFileName) == 0) {
            busy = d->cfg->flags & 1;
            if (busy == 0) {
                internStarRec_PAL_free(d->fileName);
                p = internStarRec_PAL_calloc(StarRec_PAL_strlen(value) + 1, 1);
                d->fileName = p;
                if (p == NULL) {
                    CDispatcher_SendError2Router(d->disp, msgSetCalloc);
                    ret = 1;
                } else if (StarRec_PAL_strncpy(p, value, StarRec_PAL_strlen(value)) == NULL) {
                    CDispatcher_SendError2Router(d->disp, msgSetCopy);
                    ret = 1;
                } else {
                    d->fileIndex = busy;
                }
            }
            if (ConfigMgr_SetValueString(d->cfg->config, d->owner->section, monitorKeyLogFileName, value) != 0) {
                CDispatcher_SendError2Router(d->disp, msgSetString);
                ret = 1;
            } else if (ConfigMgr_StoreFile(d->cfg->config, configFile, d->owner->section, monitorKeyLogFileName) != 0) {
                CDispatcher_SendError2Router(d->disp, msgSetStoreFile);
                ret = 1;
            }
        } else if (StarRec_PAL_strcmp(name, keyFileSize) == 0) {
            if (StarRec_PAL_sscanf(value, numberFormat, &num) == -1) {
                status = monitorInvalidValue;
            } else if (num < 1058 || num > 1048576) {
                status = monitorInvalidValue;
            } else {
                if (!(d->cfg->flags & 1)) {
                    d->fileSize = num;
                }
                if (ConfigMgr_SetValueIntegerList(d->cfg->config, d->owner->section, monitorKeyLogFileSize, &num,
                                                  1) != 0) {
                    CDispatcher_SendError2Router(d->disp,
                                                 msgSetIntegerList);
                    ret = 1;
                } else if (ConfigMgr_StoreFile(d->cfg->config, configFile, d->owner->section, monitorKeyLogFileSize) !=
                           0) {
                    CDispatcher_SendError2Router(d->disp, msgSetStoreFile);
                    ret = 1;
                }
            }
        } else if (StarRec_PAL_strcmp(name, keyFileCount) == 0) {
            if (StarRec_PAL_sscanf(value, numberFormat, &num) == -1) {
                status = monitorInvalidValue;
            } else if (num < 1 || num > 100) {
                status = monitorInvalidValue;
            } else {
                if (!(d->cfg->flags & 1)) {
                    d->fileCount = num;
                }
                if (ConfigMgr_SetValueIntegerList(d->cfg->config, d->owner->section, monitorKeyLogFileCount, &num,
                                                  1) != 0) {
                    CDispatcher_SendError2Router(d->disp,
                                                 msgSetIntegerList);
                    ret = 1;
                } else if (ConfigMgr_StoreFile(d->cfg->config, configFile, d->owner->section, monitorKeyLogFileCount) !=
                           0) {
                    CDispatcher_SendError2Router(d->disp, msgSetStoreFile);
                    ret = 1;
                }
            }
        } else if (StarRec_PAL_strcmp(name, keyStartupTrigger) == 0) {
            status = monitorInvalidValue;
        } else if (StarRec_PAL_strcmp(name, keyStartupFilter) == 0) {
            status = monitorInvalidValue;
        } else if (StarRec_PAL_strcmp(name, keyTrigger) == 0) {
            status = monitorInvalidValue;
        } else if (StarRec_PAL_strcmp(name, keyFilter) == 0) {
            status = monitorInvalidValue;
        } else if (StarRec_PAL_strcmp(name, keyTriggerPreBuf) == 0) {
            status = monitorInvalidValue;
        } else if (StarRec_PAL_strcmp(name, keyTriggerPostBuf) == 0) {
            status = monitorInvalidValue;
        } else {
            status = monitorInvalidValue;
        }
        if (ret == 0 && monitorSvcSendFVResp(d, msg, monitorErrorKey, status, NULL, NULL) != 0) {
            CDispatcher_SendError2Router(d->disp, msgSetSendFVResp);
            ret = 1;
        }
    }
    return ret;
}

static const char resultValue[] __attribute__((aligned(4))) = "ResultValue";
static const char msgInvalid[] __attribute__((aligned(4))) = "monitorGetConfigCb(): invalid message.";
static const char msgInvalidType[] __attribute__((aligned(4))) = "monitorGetConfigCb(): invalid message type.";
static const char keyName[] __attribute__((aligned(4))) = "Name";
static const char msgGetIdentifier[] __attribute__((aligned(4))) =
    "monitorGetConifgCb(): GCFStruct_GetIdentifier(Name) failed.";
static const char keyStartupLogmode[] __attribute__((aligned(4))) = "StartupLogmode";
static const char logToNone[] __attribute__((aligned(4))) = "LogToNone";
const char logToFile[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "LogToFile";
const char logToCom[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "LogToCom";
const char logToBoth[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "LogToBoth";
static const char keyBufSize[] __attribute__((aligned(4))) = "BufSize";
static const char numberFormat[] __attribute__((aligned(4))) = "%d";
static const char msgSprintf[] __attribute__((aligned(4))) = "monitorGetConfigCb(): StarRec_PAL_sprintf() failed.";
static const char keyBufMemory[] __attribute__((aligned(4))) = "BufMemory";
static const char keyPrefixTimestamp[] __attribute__((aligned(4))) = "Prefix_Timestamp";
static const char valueNo[] __attribute__((aligned(4))) = "No";
static const char valueYes[] __attribute__((aligned(4))) = "Yes";
static const char keyFileName[] __attribute__((aligned(4))) = "FileName";
static const char keyFileSize[] __attribute__((aligned(4))) = "FileSize";
static const char keyFileCount[] __attribute__((aligned(4))) = "FileCount";
static const char keyStartupTrigger[] __attribute__((aligned(4))) = "StartupTrigger";
static const char keyStartupFilter[] __attribute__((aligned(4))) = "StartupFilter";
static const char keyTrigger[] __attribute__((aligned(4))) = "Trigger";
static const char keyFilter[] __attribute__((aligned(4))) = "Filter";
static const char keyTriggerPreBuf[] __attribute__((aligned(4))) = "TriggerPreBuf";
static const char keyTriggerPostBuf[] __attribute__((aligned(4))) = "TriggerPostBuf";
static const char msgSendFVResp[] __attribute__((aligned(4))) = "monitorGetConfigCb(): monitorSvcSendFVResp() failed.";
static const char msgSetInvalid[] __attribute__((aligned(4))) = "monitorSetConfigCb(): invalid message.";
static const char msgSetInvalidType[] __attribute__((aligned(4))) = "monitorSetConfigCb(): invalid message type.";
static const char msgSetGetName[] __attribute__((aligned(4))) =
    "monitorSetConifgCb(): GCFStruct_GetIdentifier(Name) failed.";
static const char keyValue[] __attribute__((aligned(4))) = "Value";
static const char msgSetGetValue[] __attribute__((aligned(4))) =
    "monitorSetConifgCb(): GCFStruct_GetIdentifier(Value) failed.";
const char logMode[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "LogMode";
static const char msgSetIntegerList[] __attribute__((aligned(4))) =
    "monitorSetConfigCb(): ConfigMgr_SetValueIntegerList() failed.";
static const char configFile[] __attribute__((aligned(4))) = "monitor.cfg";
static const char msgSetStoreFile[] __attribute__((aligned(4))) = "monitorSetConfigCb(): ConfigMgr_StoreFile() failed.";
static const char keyMessageBufferSize[] __attribute__((aligned(4))) = "MessageBufferSize";
static const char keyMessageBufferMemory[] __attribute__((aligned(4))) = "MessageBufferMemory";
static const char keyTimestampEnable[] __attribute__((aligned(4))) = "TimestampEnable";
static const char msgSetCalloc[] __attribute__((aligned(4))) = "monitorSetConifgCb(): StarRec_PAL_calloc() failed.";
static const char msgSetCopy[] __attribute__((aligned(4))) = "monitorSetConifgCb(): gcf_strncpy() failed.";
static const char msgSetString[] __attribute__((aligned(4))) =
    "monitorSetConfigCb(): ConfigMgr_SetValueString() failed.";
static const char msgSetSendFVResp[] __attribute__((aligned(4))) =
    "monitorSetConfigCb(): monitorSvcSendFVResp() failed.";
