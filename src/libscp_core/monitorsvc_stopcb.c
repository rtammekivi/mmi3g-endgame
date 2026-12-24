#include "scp.h"

extern const char monitorOk[] __attribute__((visibility("hidden")));
extern const char monitorError[] __attribute__((visibility("hidden")));
extern const char monitorErrorKey[] __attribute__((visibility("hidden")));

typedef struct StMon {
    int a0[10];
    int mode;
} StMon;

typedef struct StSvc {
    void *disp;
    int a4[25];
    int header;
    int a108;
    StMon *monitor;
} StSvc;

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_CreateRespHeader(int *msg, int *header);
int sSSSMonitor_Dispatch(void *a, const char *cmd, int b, int c, int d, int e, int f, int g) __asm__("FUN_0001f7c0");
int sMonitor_SendFVResp(StSvc *s, int *msg, const char *key, const char *value, int a, int b) __asm__("FUN_0001afb0");
int sMonitorSvc_CBStop(StSvc *s, int *msg) __asm__("FUN_0001c9f0");

static const char stopInvalidMsg[] __attribute__((aligned(4))) = "monitorStopCb(): invalid message.";
static const char stopInvalidMsgType[] __attribute__((aligned(4))) = "monitorStopCb(): invalid message type.";
static const char stopSendRespFailed[] __attribute__((aligned(4))) =
    "monitorStopCb(): monitorSvcSendFVResp() failed.";
static const char stopCreateRespFailed[] __attribute__((aligned(4))) =
    "monitorStopCb(): GCFStruct_CreateRespHeader() failed.";
const char monitorStopCmd[] __attribute__((visibility("hidden"), aligned(4))) = "STOP";

int sMonitorSvc_CBStop(StSvc *s, int *msg)
{
    int ret = 0;
    const char *result = monitorOk;
    register StSvc *d __asm__ ("r9");

    if (s == NULL) {
        ret = 1;
    } else if (d = s, msg == NULL) {
        CDispatcher_SendError2Router(s->disp, stopInvalidMsg);
        ret = 1;
    } else if (*msg != 1) {
        CDispatcher_SendError2Router(s->disp, stopInvalidMsgType);
        ret = 1;
    } else if (s->monitor->mode != 0) {
        if (s->header != 0) {
            if (sMonitor_SendFVResp(s, msg, monitorErrorKey, monitorError, 0, 0) != 0) {
                CDispatcher_SendError2Router(d->disp, stopSendRespFailed);
                ret = 1;
            }
        } else if (GCFStruct_CreateRespHeader(msg, &d->header) != 0) {
            CDispatcher_SendError2Router(d->disp, stopCreateRespFailed);
            ret = 1;
        } else if (sSSSMonitor_Dispatch(NULL, monitorStopCmd, 0, 0, 0, 0, 0, 0) != 0) {
            s->monitor->mode = 0;
            if (sMonitor_SendFVResp(d, msg, monitorErrorKey, result, 0, 0) != 0) {
                CDispatcher_SendError2Router(d->disp, stopSendRespFailed);
                ret = 1;
            }
        }
    } else if (sMonitor_SendFVResp(s, msg, monitorErrorKey, result, 0, 0) != 0) {
        CDispatcher_SendError2Router(d->disp, stopSendRespFailed);
        ret = 1;
    }
    return ret;
}
