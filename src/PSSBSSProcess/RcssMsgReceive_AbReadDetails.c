/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssAbEntry {
    int entryId;
    char pad4[0xb4 - 4];
    void *data;
    int pos;
    int padbc;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int RcssMsg_GetInteger(void *gcf, const char *key, int *out) __asm__("FUN_08107bd8");
int RcssMsgReceive_AbEntry(struct RcssSrv *s, void *msg, struct RcssAbEntry *e) __asm__("FUN_0810d5d8");
int RcssMsgReceive_AbReadDetails(struct RcssSrv *s, void *msg) __asm__("FUN_0810db2c");

extern const char id_abEntryId[] __asm__("s_082faef4");
extern const char msg_abReadInvalid[] __asm__("s_082fd780");
extern const char msg_abReadEmpty[] __asm__("s_082fd7b0");
extern const char msg_abReadEntry[] __asm__("s_082fd804");
extern const char msg_abReadResp[] __asm__("s_082fd844");

int RcssMsgReceive_AbReadDetails(struct RcssSrv *s, void *msg)
{
    struct RcssAbEntry e;
    int ok = 1;

    StarRec_PAL_memset(&e, 0, sizeof(e));
    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_abReadInvalid);
        ok = 0;
    } else if (RcssMsg_GetInteger(msg, id_abEntryId, &e.entryId) != 0) {
        CDispatcher_SendInfo2Router(s->owner, msg_abReadEmpty);
        return 3;
    } else {
        if (RcssMsgReceive_AbEntry(s, msg, &e) != 3) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_abReadEntry);
        }
        if (ok != 0) {
            if (GRemote_onSendResp(s->grc, 186, &e, 0) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_abReadResp);
                ok = 0;
            }
        }
    }
    if (e.data != 0)
        internStarRec_PAL_free(e.data);
    if (ok != 0)
        return 3;
    return 0;
}
