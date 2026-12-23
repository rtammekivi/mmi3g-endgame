#include "scp.h"

typedef struct MonitorCfg {
    char pad[24];
    int bufSize;
    int bufMemory;
    int prefixTimestamp;
    unsigned int logMode;
} MonitorCfg;

typedef struct MonitorSvc {
    void *disp;
    char pad[68];
    int fileSize;
    int fileCount;
    const char *fileName;
    char pad2[28];
    MonitorCfg *cfg;
} MonitorSvc;

extern const char monitorOk[] __asm__("d_00043f08") __attribute__((visibility("hidden")));
extern const char monitorError[] __asm__("d_00043fcc") __attribute__((visibility("hidden")));
extern const char monitorErrorKey[] __asm__("d_00043fdc") __attribute__((visibility("hidden")));
extern const char monitorInvalidValue[] __asm__("d_00045ba0") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetIdentifier(void *gcf, const char *name, const char **out);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_sprintf(char *out, const char *fmt, ...);
int monitorSvcSendFVResp(MonitorSvc *s, void *msg, const char *ident, const char *value, const char *strIdent,
                         const char *strValue) __asm__("FUN_0001afb0");
int monitorGetConfigCb(MonitorSvc *s, int *msg) __asm__("FUN_0001bc00");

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
