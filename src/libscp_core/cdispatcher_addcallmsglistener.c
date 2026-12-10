#include "scp.h"

typedef struct CDispatcherCfg {
    int a[8];
    int withParams;
} CDispatcherCfg;

extern const char rackTerm[] __asm__("d_000428c0") __attribute__((visibility("hidden")));

int CDChannel_SendError2Router(void *chan, const char *text);
int CDChannel_SendMsg2Router(void *chan, const char *msg);
int sCDispatcher_AddStdNotificationCb(void **d, int type, const char *name, const char *key, void *cb, void *arg)
    __asm__("FUN_00012674");

int CDispatcher_AddCallMsgListener(CDispatcherCfg *d, const char *name, const char *call, const char *params,
                                   const char *results, void *cb, void *arg)
{
    int ret;
    int len;
    char *msg;

    if (d == NULL || name == NULL || call == NULL || params == NULL || results == NULL || cb == NULL || arg == NULL) {
        return 2;
    }
    if (sCDispatcher_AddStdNotificationCb((void **)d, 1, name, call, cb, arg) != 0) {
        CDChannel_SendError2Router(*(void **)d, "CDispatcher_AddCallMsgListener(): CDChannel_SendMsg2Router() failed.");
        return 4;
    }
    len = StarRec_PAL_strlen("CTRL REGC ") + StarRec_PAL_strlen(name) + StarRec_PAL_strlen(" CALL=") + StarRec_PAL_strlen(call);
    if (d->withParams != 0) {
        len = len + StarRec_PAL_strlen(" PARAMS={") + StarRec_PAL_strlen(params) + StarRec_PAL_strlen("} RESULTS={") + StarRec_PAL_strlen(results) + StarRec_PAL_strlen("}");
    }
    len = len + StarRec_PAL_strlen(rackTerm);
    msg = internStarRec_PAL_malloc(len + 1);
    if (msg == NULL) {
        CDChannel_SendError2Router(*(void **)d, "CDispatcher_AddCallMsgListener(): StarRec_PAL_malloc() failed.");
        return 5;
    }
    StarRec_PAL_strcpy(msg, "CTRL REGC ");
    StarRec_PAL_strcat(msg, name);
    StarRec_PAL_strcat(msg, " CALL=");
    StarRec_PAL_strcat(msg, call);
    if (d->withParams != 0) {
        StarRec_PAL_strcat(msg, " PARAMS={");
        StarRec_PAL_strcat(msg, params);
        StarRec_PAL_strcat(msg, "} RESULTS={");
        StarRec_PAL_strcat(msg, results);
        StarRec_PAL_strcat(msg, "}");
    }
    StarRec_PAL_strcat(msg, rackTerm);
    if (CDChannel_SendMsg2Router(*(void **)d, msg) != 0) {
        CDChannel_SendError2Router(*(void **)d, "CDispatcher_AddCallMsgListener(): CDChannel_SendMsg2Router() failed.");
        internStarRec_PAL_free(msg);
        return 4;
    }
    internStarRec_PAL_free(msg);
    return 0;
}
