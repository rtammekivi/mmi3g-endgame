/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssAbCfgWnd {
    int mode;
    int viewType;
    int filter;
    int sort;
    int wndSize;
    int searchWndPreSize;
    int searchWndSize;
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_AbCfgSearchWnd(struct RcssSrv *s, struct RcssAbCfgWnd *cfg) __asm__("FUN_08112f30");

extern const char msg_acwNoServer[] __asm__("s_083020d8");
extern const char msg_acwParam[] __asm__("s_0830210c");
extern const char sfx_abConfigWindow[] __asm__("s_082f49b8");
extern const char msg_acwNoGcf[] __asm__("s_08302134");
extern const char id_mode[] __asm__("s_082f74f8");
extern const char msg_acwMode[] __asm__("s_0830215c");
extern const char id_viewType[] __asm__("s_08302190");
extern const char msg_acwViewType[] __asm__("s_0830219c");
extern const char id_filter[] __asm__("s_083021d8");
extern const char msg_acwFilter[] __asm__("s_083021e0");
extern const char id_sort[] __asm__("s_08302218");
extern const char msg_acwSort[] __asm__("s_08302220");
extern const char id_wndSize[] __asm__("s_08302254");
extern const char msg_acwWndSize[] __asm__("s_08302260");
extern const char id_searchWndSize[] __asm__("s_083022c8");
extern const char msg_acwSearchWndSize[] __asm__("s_083022d8");
extern const char id_searchWndPreSize[] __asm__("s_08302318");
extern const char msg_acwSearchWndPreSize[] __asm__("s_0830232c");
extern const char msg_acwSend[] __asm__("s_08302298");

int RcssMsgSend_AbCfgSearchWnd(struct RcssSrv *s, struct RcssAbCfgWnd *cfg)
{
    int ok = 1;
    char dst[52];
    void *gcf;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_acwNoServer);
        ok = 0;
    } else if (cfg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_acwParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, sfx_abConfigWindow);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_acwNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_mode, cfg->mode) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acwMode);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_viewType, cfg->viewType) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acwViewType);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_filter, cfg->filter) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acwFilter);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_sort, cfg->sort) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acwSort);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_wndSize, cfg->wndSize) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acwWndSize);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_searchWndSize, cfg->searchWndSize) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acwSearchWndSize);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_searchWndPreSize, cfg->searchWndPreSize) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acwSearchWndPreSize);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acwSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
