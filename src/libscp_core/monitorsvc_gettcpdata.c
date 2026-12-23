#include "scp.h"

typedef struct MonSvc {
    void *disp;
} MonSvc;

int sendErrors __attribute__((visibility("hidden"))) = 0;

int GCFDecollator_ReadGCFMsg(void *dec, char *buf, int *len);
int CDispatcher_RequestRouterMsgBuffer(void *disp, int len, char **buf);
int CDispatcher_SendRouterMsgBuffer(void *disp, char **buf, int flags);
int CDispatcher_ReleaseRouterMsgBuffer(void *disp, char **buf);
int CDispatcher_SendError2Router(void *disp, const char *text);
int sMonitorSvc_GetTcpData(void *dec, MonSvc *s) __asm__("FUN_000198f0");

int sMonitorSvc_GetTcpData(void *dec, MonSvc *s)
{
    MonSvc *d = NULL;
    char *buf = NULL;
    int ret = 0;
    int len = 0;

    if (dec == NULL || s == NULL) {
        ret = 3;
    } else {
        d = s;
        do {
            len = 0;
            ret = GCFDecollator_ReadGCFMsg(dec, buf, &len);
            if (ret != 0) {
                if (ret != 1) {
                    CDispatcher_SendError2Router(d->disp, "monitorSvcGetTcpData(): GCFDecollator_ReadGCFMsg() failed.");
                }
            } else if (CDispatcher_RequestRouterMsgBuffer(d->disp, len, &buf) != 0) {
                CDispatcher_SendError2Router(d->disp,
                                             "monitorSvcGetTcpData(): CDispatcher_RequestRouterMsgBuffer() failed.");
                ret = 1;
            } else {
                ret = GCFDecollator_ReadGCFMsg(dec, buf, &len);
                if (ret != 0) {
                    if (ret != 1) {
                        CDispatcher_SendError2Router(d->disp,
                                                     "monitorSvcGetTcpData(): GCFDecollator_ReadGCFMsg() failed.");
                    }
                } else if (CDispatcher_SendRouterMsgBuffer(d->disp, &buf, 256) != 0) {
                    if (sendErrors < 10) {
                        sendErrors++;
                        CDispatcher_SendError2Router(d->disp,
                                                     "monitorSvcGetTcpData(): CDChannel_SendRouterMsgBuffer() failed");
                    }
                    ret = 1;
                }
            }
            if (buf != NULL) {
                if (CDispatcher_ReleaseRouterMsgBuffer(d->disp, &buf) != 0) {
                    CDispatcher_SendError2Router(d->disp,
                                                 "monitorSvcGetTcpData(): CDispatcher_ReleaseRouterMsgBuffer() failed");
                    ret = 1;
                }
            }
        } while (ret == 0);
    }
    return ret;
}
