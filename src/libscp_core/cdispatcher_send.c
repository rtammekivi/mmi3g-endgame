#include "scp.h"

int CDChannel_SendMsg2Router(void *chan, void *msg);
int CDChannel_SendError2Router(void *chan, const char *text);
int CDChannel_SendInfo2Router(void *chan, void *msg);

int CDispatcher_SendMsg2Router(void **d, void *msg)
{
    int ret;

    if (d == NULL || msg == NULL) {
        ret = 2;
    } else if (CDChannel_SendMsg2Router(*d, msg) == 0) {
        ret = 0;
    } else {
        CDChannel_SendError2Router(*d, "CDispatcher_SendMsg2Router(): CDChannel_SendMsg2Router() failed.");
        ret = 4;
    }
    return ret;
}

int CDispatcher_SendError2Router(void **d, const char *text)
{
    if (d == NULL || text == NULL) {
        return 2;
    }
    return CDChannel_SendError2Router(*d, text) != 0 ? 4 : 0;
}

int CDispatcher_SendInfo2Router(void **d, void *msg)
{
    int ret;

    if (d == NULL || msg == NULL) {
        ret = 2;
    } else if (CDChannel_SendInfo2Router(*d, msg) == 0) {
        ret = 0;
    } else {
        CDChannel_SendError2Router(*d, "CDispatcher_SendInfo2Router(): CDChannel_SendInfo2Router() failed.");
        ret = 4;
    }
    return ret;
}
