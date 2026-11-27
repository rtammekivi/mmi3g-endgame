/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssUssd {
    int state;
    char data[0x2e0];
};

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int RcssMsgReceive_Ussd(struct RcssSrv *s, void *msg) __asm__("FUN_0810c914");

extern const struct RcssEnum Rcss_ussdStateEnum[] __asm__("d_08303d38");
extern const char id_ussdState[] __asm__("s_082fbff0");
extern const char id_ussdData[] __asm__("s_082f5f38");
extern const char msg_ussdInvalid[] __asm__("s_082fbfc8");
extern const char msg_ussdState[] __asm__("s_082fbff8");
extern const char msg_ussdData[] __asm__("s_082fc03c");
extern const char msg_ussdCopy[] __asm__("s_082fc07c");
extern const char msg_ussdResp[] __asm__("s_082fc0bc");

int RcssMsgReceive_Ussd(struct RcssSrv *s, void *msg)
{
    struct RcssUssd info;
    int ok = 1;
    const char *data = 0;
    const char *state = 0;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_ussdInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_ussdState, &state) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_ussdState);
            ok = 0;
        } else if (GCFStruct_GetString(msg, id_ussdData, &data) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_ussdData);
            ok = 0;
        }
        if (ok != 0) {
            info.state = RcssEnum_ToValue(Rcss_ussdStateEnum, state);
            if (StarRec_PAL_strcpy(info.data, data) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_ussdCopy);
                ok = 0;
            }
            if (GRemote_onSendResp(s->grc, 130, &info, 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_ussdResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
