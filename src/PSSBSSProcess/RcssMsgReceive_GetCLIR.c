/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssMsgIn {
    int type;
};

struct RcssClir {
    int service;
    int setting;
};

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
int RcssMsgReceive_GetCLIR(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810c7fc");

extern const struct RcssEnum Rcss_clirServiceEnum[] __asm__("d_08303f08");
extern const struct RcssEnum Rcss_clirSettingEnum[] __asm__("d_08303f38");
extern const char id_clirSetting[] __asm__("s_082fbe80");
extern const char id_clirService[] __asm__("s_082fbed0");
extern const char msg_clirInvalid[] __asm__("s_082fbe54");
extern const char msg_clirSetting[] __asm__("s_082fbe88");
extern const char msg_clirService[] __asm__("s_082fbee0");
extern const char msg_clirState[] __asm__("s_082fbf2c");
extern const char msg_clirResp[] __asm__("s_082fbf78");

int RcssMsgReceive_GetCLIR(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    const char *setting = 0;
    const char *service = 0;
    struct RcssClir c;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_clirInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_clirSetting, &setting) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_clirSetting);
            ok = 0;
        } else if (GCFStruct_GetIdentifier(msg, id_clirService, &service) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_clirService);
            ok = 0;
        }
        if (ok != 0) {
            c.setting = RcssEnum_ToValue(Rcss_clirSettingEnum, setting);
            c.service = RcssEnum_ToValue(Rcss_clirServiceEnum, service);
            if (msg->type == 4) {
                if (GRemote_onSendResp(s->grc, 133, &c, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_clirState);
                    ok = 0;
                }
            } else {
                if (GRemote_onSendResp(s->grc, 132, &c, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_clirResp);
                    ok = 0;
                }
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
