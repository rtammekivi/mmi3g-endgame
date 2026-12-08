/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int RcssMsgReceive_PowerState(struct RcssSrv *s, void *msg) __asm__("FUN_08108710");

extern const struct RcssEnum Rcss_powerStateEnum[] __asm__("d_08304420");
extern const struct RcssEnum Rcss_btaModeEnum[] __asm__("d_08304330");
extern const char msg_powerInvalid[] __asm__("s_082f6504");
extern const char id_powerState[] __asm__("s_082f6530");
extern const char msg_powerState[] __asm__("s_082f653c");
extern const char id_btaMode[] __asm__("s_082f6584");
extern const char msg_btaMode[] __asm__("s_082f6590");
extern const char id_modemReady[] __asm__("s_082f65d8");
extern const char msg_modemReady[] __asm__("s_082f65e4");
extern const char str_modemReadyOn[] __asm__("s_082f662c");
extern const char msg_resp98[] __asm__("s_082f663c");
extern const char msg_resp97[] __asm__("s_082f668c");
extern const char msg_resp100[] __asm__("s_082f66dc");
extern const char msg_resp144[] __asm__("s_082f672c");
extern const char msg_resp102[] __asm__("s_082f677c");
extern const char msg_resp108[] __asm__("s_082f67d0");
extern const char msg_resp101[] __asm__("s_082f682c");

int RcssMsgReceive_PowerState(struct RcssSrv *s, void *msg)
{
    int ok = 1;
    const char *power = 0;
    const char *bta = 0;
    const char *modem = 0;
    int old310;
    int flag = 0;
    int old308;
    register int (*tv)(const struct RcssEnum *, const char *) __asm__("r9");

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_powerInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_powerState, &power) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_powerState);
            ok = 0;
        } else {
            if (GCFStruct_GetIdentifier(msg, id_btaMode, &bta) != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_btaMode);
            if (GCFStruct_GetIdentifier(msg, id_modemReady, &modem) != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_modemReady);
            else if (StarRec_PAL_strcmp(str_modemReadyOn, modem) == 0)
                s->grc->data.f30c = ok;
            else
                s->grc->data.f30c = flag;
        }
        if (ok == 0)
            goto out;
        tv = RcssEnum_ToValue;
        old308 = s->grc->data.f308;
        old310 = s->grc->data.fd50;
        __asm__ volatile ("");
        s->grc->data.f308 = tv(Rcss_powerStateEnum, power);
        s->grc->data.fd50 = tv(Rcss_btaModeEnum, bta);
        if (s->grc->data.f308 == 3)
            s->grc->data.f30c = 1;
        if (s->grc->data.f308 != old308) {
            if (s->grc->data.f308 == 7 || s->grc->data.f308 == 10) {
                s->grc->data.f310 = 10;
                s->grc->data.f304 = 4;
                StarRec_PAL_memset(&s->grc->data.oper, 0, sizeof(s->grc->data.oper));
                flag = 1;
            } else if (s->grc->data.f308 == 3)
                flag = 1;
        }
        if (GRemote_onSendResp(s->grc, 98, &old310, 0) == 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_resp98);
        }
        if (GRemote_onSendResp(s->grc, 97, 0, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_resp97);
            ok = 0;
        } else if (flag != 0 && s->grc->data.f310 <= 11) {
            if (GRemote_onSendResp(s->grc, 100, 0, 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_resp100);
                ok = 0;
            } else if (s->grc->data.f308 == 3) {
                if (GRemote_onSendResp(s->grc, 144, 0, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_resp144);
                    ok = 0;
                } else {
                    if (s->grc->data.f304 != 4) {
                        if (GRemote_onSendResp(s->grc, 102, 0, 0) == 0) {
                            if (s != 0)
                                CDispatcher_SendError2Router(s->owner, msg_resp102);
                            ok = 0;
                        } else if (s->grc->data.oper.name[0] != 0 && GRemote_onSendResp(s->grc, 108, 0, 0) == 0) {
                            if (s != 0)
                                CDispatcher_SendError2Router(s->owner, msg_resp108);
                            ok = 0;
                        }
                    }
                    if (GRemote_onSendResp(s->grc, 101, 0, 0) == 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_resp101);
                        ok = 0;
                    }
                }
            }
        }
    }
    if (ok != 0)
        return 3;
out:
    return 0;
}
