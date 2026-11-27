/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    void *gcfMsgMgr;
    char pad10[4];
    void *eventMgr;
    char pad18[0x100 - 0x18];
    void *strArray;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DiscardAll(void *m) __asm__("FUN_08046ae4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_abortAll[] __asm__("s_0838aa7c");
extern const char msg_sysCallDeInit[] __asm__("s_0838aac0");
extern const char msg_eventDeInit[] __asm__("s_0838aafc");
extern const char msg_gcfDeInit[] __asm__("s_0838ab3c");
extern const char msg_strArrayDeInit[] __asm__("s_0838ab84");

int MediaPlayer_DeInit(struct MediaPlayer **pp) __asm__("FUN_081fcd5c");

int MediaPlayer_DeInit(struct MediaPlayer **pp)
{
    int ret = 0;
    struct MediaPlayer *m;

    if (pp == 0 || (m = *pp) == 0) {
        ret = 1;
        goto out;
    }
    if (m->sysCallMgr != 0) {
        if (SysCallMgr_AbortAll(m->sysCallMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_abortAll);
        }
        if (SysCallMgr_DeInit(&m->sysCallMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sysCallDeInit);
        }
    }
    if (m->eventMgr != 0 && EventMgr_DeInit(&m->eventMgr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_eventDeInit);
    }
    if (m->gcfMsgMgr != 0) {
        GCFMsgMgr_DiscardAll(m->gcfMsgMgr);
        if (GCFMsgMgr_DeInit(&m->gcfMsgMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_gcfDeInit);
        }
    }
    if (m->strArray != 0 && GCFStrArray_DeInit(&m->strArray) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_strArrayDeInit);
    }
    internStarRec_PAL_free(m);
out:
    return ret;
}
