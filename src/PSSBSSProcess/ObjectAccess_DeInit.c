/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccess {
    void *owner;
    char pad04[4];
    void *gcfMsgMgr;
    void *eventMgr;
    void *mutex;
    void *core;
    void *container;
    char pad1c[4];
    char *name;
    void *buf24;
    char pad28[0x34 - 0x28];
    void *buf34;
    char pad38[0x40 - 0x38];
    void *strArray;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int ObjectAccessMgr_Remove(const char *name) __asm__("FUN_0806affc");
int ObjectAccessCore_DeInit(void **core) __asm__("FUN_08079d80");
int ObjectAccessMgr_DeInit(void) __asm__("FUN_0806aef8");
int ObjectContainer_DeInit(void **container) __asm__("FUN_08090444");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DiscardAll(void *m) __asm__("FUN_08046ae4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int StarRec_PAL_MutexDeInit(void **m) __asm__("FUN_08046924");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");

extern const char msg_removeFailed[] __asm__("s_0826f508");
extern const char msg_coreFailed[] __asm__("s_0826f550");
extern const char msg_mgrFailed[] __asm__("s_0826f598");
extern const char msg_containerFailed[] __asm__("s_0826f5e0");
extern const char msg_eventFailed[] __asm__("s_0826f624");
extern const char msg_gcfFailed[] __asm__("s_0826f664");
extern const char msg_strArrayFailed[] __asm__("s_0826f6a4");
extern const char msg_mutexFailed[] __asm__("s_0826f6e8");

int ObjectAccess_DeInit(struct ObjectAccess **pp) __asm__("FUN_0806a7d0");

int ObjectAccess_DeInit(struct ObjectAccess **pp)
{
    int ret = 0;
    struct ObjectAccess *m;

    if (pp == 0 || (m = *pp) == 0)
        ret = 1;
    else {
        if (m->core != 0) {
            if (ObjectAccessMgr_Remove(m->name) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_removeFailed);
            }
            if (ObjectAccessCore_DeInit(&m->core) != 1) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_coreFailed);
            }
        }
        if (ObjectAccessMgr_DeInit() != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mgrFailed);
        }
        if (m->container != 0 && ObjectContainer_DeInit(&m->container) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_containerFailed);
        }
        if (m->eventMgr != 0 && EventMgr_DeInit(&m->eventMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_eventFailed);
        }
        if (m->gcfMsgMgr != 0) {
            GCFMsgMgr_DiscardAll(m->gcfMsgMgr);
            if (GCFMsgMgr_DeInit(&m->gcfMsgMgr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_gcfFailed);
            }
        }
        if (m->strArray != 0 && GCFStrArray_DeInit(&m->strArray) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_strArrayFailed);
        }
        if (m->mutex != 0 && StarRec_PAL_MutexDeInit(&m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mutexFailed);
        }
        if (m->name != 0)
            StarRec_PAL_MemFree(m->name);
        if (m->buf24 != 0)
            StarRec_PAL_MemFree(m->buf24);
        if (m->buf34 != 0)
            StarRec_PAL_MemFree(m->buf34);
        StarRec_PAL_MemFree(m);
    }
    return ret;
}
