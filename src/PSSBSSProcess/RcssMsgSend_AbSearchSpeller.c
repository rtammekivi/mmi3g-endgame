/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssAbSearchSpeller {
    int mode;
    char character[1];
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_AbSearchSpeller(struct RcssSrv *s, struct RcssAbSearchSpeller *sp) __asm__("FUN_0811334c");

extern const struct RcssEnum Rcss_abSpellerModeEnum[] __asm__("d_08303f70");
extern const char msg_assNoServer[] __asm__("s_083025d4");
extern const char msg_assParam[] __asm__("s_08302610");
extern const char sfx_abSearchSpeller[] __asm__("s_082f4a10");
extern const char msg_assNoGcf[] __asm__("s_08302640");
extern const char msg_assModeType[] __asm__("s_08302670");
extern const char id_spellerMode[] __asm__("s_083026ac");
extern const char msg_assMode[] __asm__("s_083026bc");
extern const char id_character[] __asm__("s_08302700");
extern const char msg_assCharacter[] __asm__("s_0830270c");
extern const char msg_assSend[] __asm__("s_0830274c");

int RcssMsgSend_AbSearchSpeller(struct RcssSrv *s, struct RcssAbSearchSpeller *sp)
{
    int ok = 1;
    char dst[52];
    void *gcf;
    const char *mode;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_assNoServer);
        ok = 0;
    } else if (sp == 0) {
        CDispatcher_SendError2Router(s->owner, msg_assParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, sfx_abSearchSpeller);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_assNoGcf);
        ok = 0;
    } else {
        mode = RcssEnum_ToName(Rcss_abSpellerModeEnum, sp->mode);
        if (mode == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_assModeType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_spellerMode, mode) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_assMode);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_character, sp->character) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_assCharacter);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_assSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
