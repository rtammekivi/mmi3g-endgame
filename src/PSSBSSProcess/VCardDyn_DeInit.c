/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad04[4];
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    void *strArray;
    char pad18[4];
    void *msgQueue;
    char pad20[4];
    void *strCodecMgr;
    char pad28[0x74 - 0x28];
    void *buffer;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DiscardAll(void *m) __asm__("FUN_08046ae4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_abortAll[] __asm__("s_082b39c4");
extern const char msg_sysCallMgr[] __asm__("s_082b3a04");
extern const char msg_eventMgr[] __asm__("s_082b3a3c");
extern const char msg_gcfMsgMgr[] __asm__("s_082b3a78");
extern const char msg_msgQueue[] __asm__("s_082b3ab4");
extern const char msg_strArray[] __asm__("s_082b3af0");

int VCardDyn_DeInit(struct VCardDyn **pp) __asm__("FUN_0809adc4");

int VCardDyn_DeInit(struct VCardDyn **pp)
{
    int err = 0;
    struct VCardDyn *c;

    if (pp == 0)
        err = 1;
    else if ((c = *pp) == 0)
        err = 1;
    else {
        if (c->sysCallMgr != 0) {
            if (SysCallMgr_AbortAll(c->sysCallMgr) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_abortAll);
            }
            if (SysCallMgr_DeInit(&c->sysCallMgr) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_sysCallMgr);
            }
        }
        if (c->eventMgr != 0 && EventMgr_DeInit(&c->eventMgr) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_eventMgr);
        }
        if (c->gcfMsgMgr != 0) {
            GCFMsgMgr_DiscardAll(c->gcfMsgMgr);
            if (GCFMsgMgr_DeInit(&c->gcfMsgMgr) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_gcfMsgMgr);
            }
        }
        if (c->strCodecMgr != 0)
            StarRec_StrCodecMgrDeInit(&c->strCodecMgr);
        if (c->msgQueue != 0 && MsgQueue_DeInit(&c->msgQueue) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_msgQueue);
        }
        if (c->strArray != 0 && GCFStrArray_DeInit(&c->strArray) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_strArray);
        }
        if (c->buffer != 0)
            internStarRec_PAL_free(c->buffer);
        internStarRec_PAL_free(c);
    }
    return err;
}
