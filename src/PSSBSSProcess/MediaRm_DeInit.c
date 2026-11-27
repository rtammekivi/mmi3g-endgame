/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    void *gcfMsgMgr;
    char pad10[4];
    void *eventMgr;
    char pad18[0x224 - 0x18];
    void *strArray;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DiscardAll(void *m) __asm__("FUN_08046ae4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int MediaRm_ResMgr_DeInit(struct MediaRm *m) __asm__("FUN_081ff8e8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_abortAll[] __asm__("s_0838de50");
extern const char msg_sysCallDeInit[] __asm__("s_0838de90");
extern const char msg_eventDeInit[] __asm__("s_0838dec8");
extern const char msg_gcfDeInit[] __asm__("s_0838df04");
extern const char msg_strArrayDeInit[] __asm__("s_0838df48");
extern const char msg_resMgrDeInit[] __asm__("s_0838df88");

int MediaRm_DeInit(struct MediaRm **pp) __asm__("FUN_081fe6c4");

int MediaRm_DeInit(struct MediaRm **pp)
{
    int ret = 0;
    struct MediaRm *m;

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
    if (m != 0 && MediaRm_ResMgr_DeInit(m) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_resMgrDeInit);
    }
    internStarRec_PAL_free(m);
out:
    return ret;
}
