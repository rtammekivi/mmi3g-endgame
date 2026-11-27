/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int RemoteCtrl_SendGCFResp(struct RcssSrv *c, void *gcf, const char *ident, const char *value) __asm__("FUN_080fd4f0");
int RemoteCtrl_SwitchAudio(struct RcssSrv *s, int on) __asm__("FUN_080fec90");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int RcssMsgSend_RespSetAudio(struct RcssSrv *s, const int *result) __asm__("FUN_081082dc");
int RcssMsgReceive_SetAudio(void *p, void *msg) __asm__("FUN_081083b4");

extern const struct RcssEnum Rcss_resultEnum[] __asm__("d_08304478");
extern const char id_result[] __asm__("s_082f5b0c");
extern const char id_resultNotAllowed[] __asm__("s_082f586c");
extern const char id_switch[] __asm__("s_082f6108");
extern const char msg_respSetAudioNone[] __asm__("s_082f6054");
extern const char msg_respSetAudioSend[] __asm__("s_082f609c");
extern const char msg_setAudioInvalid[] __asm__("s_082f60dc");
extern const char msg_setAudioSwitch[] __asm__("s_082f6110");
extern const char msg_setAudioHeader[] __asm__("s_082f6154");
extern const char msg_setAudioBusy[] __asm__("s_082f6194");
extern const char msg_setAudioSend[] __asm__("s_082f61dc");
extern const char msg_setAudioFailed[] __asm__("s_082f621c");
extern const char msg_setAudioResp[] __asm__("s_082f6258");

int RcssMsgSend_RespSetAudio(struct RcssSrv *s, const int *result)
{
    int ok = 1;

    if (s == 0)
        return 0;
    if (*result != 0xffff) {
        if (s->grc->cfg.f84 == 1)
            s->grc->cfg.f84 = 0;
        else if (s->grc->cfg.f84 == 3)
            s->grc->cfg.f84 = 2;
    } else {
        if (s->grc->cfg.f84 == 1)
            s->grc->cfg.f84 = 2;
        else if (s->grc->cfg.f84 == 3)
            s->grc->cfg.f84 = 0;
    }
    if (s->pending == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_respSetAudioNone);
        ok = 0;
    } else {
        if (RemoteCtrl_SendGCFResp(s, s->pending, id_result, RcssEnum_ToName(Rcss_resultEnum, *result)) != 0) {
            GCFStruct_FreeGCFStruct(s->pending);
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_respSetAudioSend);
            ok = 0;
        }
        s->pending = 0;
    }
    return ok * 2;
}

int RcssMsgReceive_SetAudio(void *p, void *msg)
{
    int *sw = 0;
    void *resp;
    int result;
    int ok = 1;
    struct RcssSrv *s = p;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_setAudioInvalid);
        ok = 0;
    } else if (GCFStruct_GetInteger(msg, id_switch, &sw) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_setAudioSwitch);
        ok = 0;
    } else {
        resp = 0;
        if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_setAudioHeader);
            ok = 0;
        } else if (s->pending != 0) {
            CDispatcher_SendInfo2Router(s->owner, msg_setAudioBusy);
            if (RemoteCtrl_SendGCFResp(s, resp, id_result, id_resultNotAllowed) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(s->owner, msg_setAudioSend);
                ok = 0;
            }
        } else {
            s->pending = resp;
            if (*sw > 0)
                s->grc->cfg.f84 = 1;
            else
                s->grc->cfg.f84 = 3;
            if (RemoteCtrl_SwitchAudio(s, *sw > 0) != 0) {
                result = 0;
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_setAudioFailed);
                ok = 0;
                if (RcssMsgSend_RespSetAudio(s, &result) == 0 && s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_setAudioResp);
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
