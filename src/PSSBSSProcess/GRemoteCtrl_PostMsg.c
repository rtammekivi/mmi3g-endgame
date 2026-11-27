/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssSendEntry {
    unsigned int id;
    int (*send)(struct RcssSrv *s, const void *data, int len);
};

int GRemoteCtrl_PostMsg(struct RcssSrv *s, unsigned int id, const void *data, int len) __asm__("FUN_0810e414");

extern struct RcssSendEntry RcssSend_table[] __asm__("d_083aff38");
extern const char msg_noBthsServer[] __asm__("s_082fe390");

int GRemoteCtrl_PostMsg(struct RcssSrv *s, unsigned int id, const void *data, int len)
{
    struct RcssSendEntry *e = RcssSend_table;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    for (; e->id != 0 || e->send != 0; e++) {
        if (e->id == id) {
            if (e->send != 0)
                return e->send(s, data, len);
            return 3;
        }
    }
    return 0;
}
