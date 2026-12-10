#include "scp.h"

typedef struct CDispRack {
    void *chan;
} CDispRack;

extern const char rackTerm[] __asm__("d_000428c0") __attribute__((visibility("hidden")));

int CDChannel_SendError2Router(void *chan, const char *text);
int CDChannel_SendMsg2Router(void *chan, const char *msg);
int sCDispatcher_SendCtrlRack(CDispRack *d, const char *args) __asm__("FUN_00013810");

int sCDispatcher_SendCtrlRack(CDispRack *d, const char *args)
{
    char *buf;

    if (d == NULL || args == NULL) {
        return 2;
    }
    buf = internStarRec_PAL_malloc(StarRec_PAL_strlen("CTRL RACK ") + StarRec_PAL_strlen(args) +
                                   StarRec_PAL_strlen(rackTerm) + 1);
    if (buf == NULL) {
        CDChannel_SendError2Router(d->chan, "sCDispatcher_SendCtrlRack(): no memory available.");
        return 5;
    }
    StarRec_PAL_strcpy(buf, "CTRL RACK ");
    StarRec_PAL_strcat(buf, args);
    StarRec_PAL_strcat(buf, rackTerm);
    if (CDChannel_SendMsg2Router(d->chan, buf) != 0) {
        CDChannel_SendError2Router(d->chan, "sCDispatcher_SendCtrlRack(): CDChannel_SendMsg2Router() RACK failed.");
        internStarRec_PAL_free(buf);
        return 4;
    }
    internStarRec_PAL_free(buf);
    return 0;
}
