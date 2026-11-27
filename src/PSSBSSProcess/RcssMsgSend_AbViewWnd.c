/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssAbViewWnd {
    int entryId;
    int move;
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_AbViewWnd(struct RcssSrv *s, struct RcssAbViewWnd *v) __asm__("FUN_081130f8");

extern const struct RcssEnum Rcss_abMoveEnum[] __asm__("d_08303f98");
extern const char msg_avwNoServer[] __asm__("s_08302370");
extern const char msg_avwParam[] __asm__("s_083023a4");
extern const char sfx_abViewWindow[] __asm__("s_082f49e0");
extern const char msg_avwNoGcf[] __asm__("s_083023cc");
extern const char id_entryId[] __asm__("s_082faef4");
extern const char msg_avwEntryId[] __asm__("s_083023f8");
extern const char msg_avwMoveType[] __asm__("s_08302430");
extern const char id_move[] __asm__("s_0830245c");
extern const char msg_avwMove[] __asm__("s_08302464");
extern const char msg_avwSend[] __asm__("s_0830249c");

int RcssMsgSend_AbViewWnd(struct RcssSrv *s, struct RcssAbViewWnd *v)
{
    int ok = 1;
    char dst[52];
    void *gcf;
    const char *name;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_avwNoServer);
        ok = 0;
    } else if (v == 0) {
        CDispatcher_SendError2Router(s->owner, msg_avwParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, sfx_abViewWindow);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_avwNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_entryId, v->entryId) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_avwEntryId);
            ok = 0;
        } else if ((name = RcssEnum_ToName(Rcss_abMoveEnum, v->move)) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_avwMoveType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_move, name) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_avwMove);
            ok = 0;
        }
        if (ok != 0 && RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_avwSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
