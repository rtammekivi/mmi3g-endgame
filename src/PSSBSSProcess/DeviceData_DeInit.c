/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad04[4];
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *gcfMsgMgr2;
    void *eventMgr;
    void *shm2;
    void *shm3;
    void *shm1;
    void *shm4;
    char pad28[0x88 - 0x28];
    void *strArray;
    char pad8c[0xec - 0x8c];
    void *msgQueue;
    char padf0[0x428 - 0xf0];
    void **list;
    char pad42c[0x598 - 0x42c];
    void *strArray2;
    char pad59c[0x630 - 0x59c];
    void *buf1;
    void *buf2;
    char pad638[0x688 - 0x638];
    void *buf0;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int SharedMemAccess_Destroy(void **pp) __asm__("FUN_0805c768");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_abortAll[] __asm__("s_08286b00");
extern const char msg_sysCallMgr[] __asm__("s_08286b44");
extern const char msg_eventMgr[] __asm__("s_08286b80");
extern const char msg_gcfMsgMgr2[] __asm__("s_08286bc0");
extern const char msg_gcfMsgMgr[] __asm__("s_08286c00");
extern const char msg_shm1[] __asm__("s_08286c40");
extern const char msg_shm2[] __asm__("s_08286c88");
extern const char msg_shm3[] __asm__("s_08286cd0");
extern const char msg_shm4[] __asm__("s_08286d18");
extern const char msg_msgQueue[] __asm__("s_08286d60");
extern const char msg_strArray[] __asm__("s_08286da0");
extern const char msg_strArray2[] __asm__("s_08286de0");

int DeviceData_DeInit(struct DeviceData **pp) __asm__("FUN_0807a48c");

int DeviceData_DeInit(struct DeviceData **pp)
{
    int err = 0;
    struct DeviceData *c;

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
        if (c->gcfMsgMgr2 != 0 && GCFMsgMgr_DeInit(&c->gcfMsgMgr2) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_gcfMsgMgr2);
        }
        if (c->gcfMsgMgr != 0 && GCFMsgMgr_DeInit(&c->gcfMsgMgr) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_gcfMsgMgr);
        }
        if (c->shm1 != 0 && SharedMemAccess_Destroy(&c->shm1) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_shm1);
        }
        if (c->shm2 != 0 && SharedMemAccess_Destroy(&c->shm2) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_shm2);
        }
        if (c->shm3 != 0 && SharedMemAccess_Destroy(&c->shm3) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_shm3);
        }
        if (c->shm4 != 0 && SharedMemAccess_Destroy(&c->shm4) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_shm4);
        }
        if (c->msgQueue != 0 && MsgQueue_DeInit(&c->msgQueue) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_msgQueue);
        }
        if (c->strArray != 0 && GCFStrArray_DeInit(&c->strArray) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_strArray);
        }
        if (c->strArray2 != 0 && GCFStrArray_DeInit(&c->strArray2) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_strArray2);
        }
        internStarRec_PAL_free(c->buf0);
        c->buf0 = 0;
        internStarRec_PAL_free(c->buf1);
        c->buf1 = 0;
        internStarRec_PAL_free(c->buf2);
        c->buf2 = 0;
        if (c->list != 0) {
            internStarRec_PAL_free(*c->list);
            *c->list = 0;
            internStarRec_PAL_free(c->list);
            c->list = 0;
        }
        internStarRec_PAL_free(c);
    }
    return err;
}
