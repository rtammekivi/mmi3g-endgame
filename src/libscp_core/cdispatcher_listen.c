#include "scp.h"

int CDChannel_SendError2Router(void *chan, const char *text);
int sCDispatcher_AddStdNotificationCb(void **d, int type, const char *name, const char *key, void *cb, void *arg)
    __asm__("FUN_00012674");

int CDispatcher_AddRespMsgListener(void **d, const char *name, const char *key, void *cb, void *arg)
{
    return sCDispatcher_AddStdNotificationCb(d, 2, name, key, cb, arg);
}

int CDispatcher_AddRespMsgListenerSrc(void **d, const char *name, const char *key, void *cb, void *arg)
{
    int ret = 2;

    if (d == NULL) {
    } else if (name == NULL) {
        CDChannel_SendError2Router(*d, "CDispatcher_AddRespMsgListenerSrc(): invalid parameter.");
    } else if (*name == '\0') {
        CDChannel_SendError2Router(*d, "CDispatcher_AddRespMsgListenerSrc(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 2;
    } else if (key == NULL) {
        CDChannel_SendError2Router(*d, "CDispatcher_AddRespMsgListenerSrc(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 2;
    } else if (*key == '\0') {
        CDChannel_SendError2Router(*d, "CDispatcher_AddRespMsgListenerSrc(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 2;
    } else {
        ret = sCDispatcher_AddStdNotificationCb(d, 2, name, key, cb, arg);
        if (ret != 0) {
            CDChannel_SendError2Router(*d, "CDispatcher_AddRespMsgListenerSrc(): sCDispatcher_AddStdNotificationCb() failed.");
        }
    }
    return ret;
}

int CDispatcher_AddAbrtMsgListener(void **d, const char *name, const char *key, void *cb, void *arg)
{
    return sCDispatcher_AddStdNotificationCb(d, 3, name, key, cb, arg);
}

int CDispatcher_AddEvntMsgListener(void **d, const char *name, const char *key, void *cb, void *arg)
{
    return sCDispatcher_AddStdNotificationCb(d, 4, name, key, cb, arg);
}
