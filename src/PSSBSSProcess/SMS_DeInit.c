/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad04[4];
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    char pad14[4];
    void *shm;
    char pad1c[0x5c - 0x1c];
    void *buffer;
    char pad60[0x7c - 0x60];
    void *strArray;
    char pad80[0x154 - 0x80];
    void *mutex;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int SharedMemAccess_Destroy(void **pp) __asm__("FUN_0805c768");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_abortAll[] __asm__("s_082a5e0c");
extern const char msg_sysCallMgr[] __asm__("s_082a5e48");
extern const char msg_eventMgr[] __asm__("s_082a5e7c");
extern const char msg_gcfMsgMgr[] __asm__("s_082a5eb4");
extern const char msg_shm[] __asm__("s_082a5eec");
extern const char msg_mutex[] __asm__("s_082a5f2c");
extern const char msg_strArray[] __asm__("s_082a5f6c");

int SMS_DeInit(struct SMS **pp) __asm__("FUN_080909e4");

int SMS_DeInit(struct SMS **pp)
{
    int err = 0;
    struct SMS *c;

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
        if (c->gcfMsgMgr != 0 && GCFMsgMgr_DeInit(&c->gcfMsgMgr) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_gcfMsgMgr);
        }
        if (c->shm != 0 && SharedMemAccess_Destroy(&c->shm) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_shm);
        }
        if (c->mutex != 0 && StarRec_PAL_MutexDeInit(&c->mutex) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_mutex);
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
