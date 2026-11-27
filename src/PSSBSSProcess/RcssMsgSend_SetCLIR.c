/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfStruct(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SetCLIR(struct RcssSrv *s, const int *setting) __asm__("FUN_08110ea4");

extern const struct RcssEnum Rcss_clirSettingEnum[] __asm__("d_08303f38");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char id_clirSetting[] __asm__("s_082fbe80");
extern const char msg_setClirNull[] __asm__("s_082ffed0");
extern const char cmd_setClir[] __asm__("s_082ffef8");
extern const char msg_setClirNoGcf[] __asm__("s_082fff04");
extern const char msg_setClirInvalid[] __asm__("s_082fff2c");
extern const char msg_setClirAppend[] __asm__("s_082fff5c");
extern const char msg_setClirSend[] __asm__("s_082fff94");

int RcssMsgSend_SetCLIR(struct RcssSrv *s, const int *setting)
{
    char dst[52];
    void *gcf;
    const char *name;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    if (setting == 0) {
        CDispatcher_SendError2Router(s->owner, msg_setClirNull);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, cmd_setClir);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_setClirNoGcf);
        ok = 0;
    } else {
        name = RcssEnum_ToName(Rcss_clirSettingEnum, *setting);
        if (name == 0) {
            CDispatcher_SendError2Router(s->owner, msg_setClirInvalid);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_clirSetting, name) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_setClirAppend);
            ok = 0;
        }
        if (ok != 0) {
            if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_setClirSend);
                ok = 0;
            }
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
