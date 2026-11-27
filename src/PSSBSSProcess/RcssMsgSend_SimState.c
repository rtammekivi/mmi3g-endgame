/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int RcssMsgSend_SimState(struct RcssSrv *s, const int *state) __asm__("FUN_08110128");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char sfx_setSimState[] __asm__("s_082ff6a4");
extern const char msg_simStateGcf[] __asm__("s_082ff6b4");
extern const char id_simInserted[] __asm__("s_082ff6dc");
extern const char id_simNoSim[] __asm__("s_082ff6f0");
extern const char id_simState[] __asm__("s_082ff700");
extern const char msg_simStateAppend[] __asm__("s_082ff70c");
extern const char msg_simStateSend[] __asm__("s_082ff738");

int RcssMsgSend_SimState(struct RcssSrv *s, const int *state)
{
    void *gcf;
    int ok = 1;
    char name[52];

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(name, s->server);
    StarRec_PAL_strcat(name, sfx_setSimState);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_simStateGcf);
    } else {
        if (GCFStruct_AppendIdentFV(gcf, id_simState, *state == 0 ? id_simInserted : id_simNoSim) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_simStateAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_simStateSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
