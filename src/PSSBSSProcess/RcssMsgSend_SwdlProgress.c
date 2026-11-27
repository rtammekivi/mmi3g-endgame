/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SwdlProgress(struct RcssSrv *s, int *state, int percent) __asm__("FUN_081148b8");

extern const struct RcssEnum Rcss_swdlStateEnum[] __asm__("d_08303db8");
extern const char msg_spNoServer[] __asm__("s_08303bf4");
extern const char msg_spParam[] __asm__("s_08303c2c");
extern const char ev_spProgress[] __asm__("s_08303c58");
extern const char msg_spNoGcf[] __asm__("s_08303c70");
extern const char msg_spState[] __asm__("s_08303c9c");
extern const char id_spState[] __asm__("s_082fbff0");
extern const char id_spPercent[] __asm__("s_08303ccc");
extern const char msg_spAppend[] __asm__("s_08303cd4");
extern const char msg_spSend[] __asm__("s_08303d04");

int RcssMsgSend_SwdlProgress(struct RcssSrv *s, int *state, int percent)
{
    void *evt = 0;
    int ok = 1;
    const char *name;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_spNoServer);
        ok = 0;
    } else if (state == 0) {
        CDispatcher_SendError2Router(s->owner, msg_spParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    if (GCFStruct_CreateEvnt(s->server, ev_spProgress, &evt) != 0 || evt == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_spNoGcf);
        ok = 0;
    } else if ((name = RcssEnum_ToName(Rcss_swdlStateEnum, *state)) == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_spState);
        ok = 0;
    } else if (GCFStruct_AppendIdentFV(evt, id_spState, name) != 0
               || GCFStruct_AppendIntFV(evt, id_spPercent, percent) != 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_spAppend);
        ok = 0;
    } else if (RemoteCtrl_SendGcfMsg(s, evt) == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_spSend);
        ok = 0;
    }
    if (ok == 0 && evt != 0) {
        GCFStruct_FreeGCFStruct(evt);
        return 0;
    }
    return 3;
}
