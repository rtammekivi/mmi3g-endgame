/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad004[0x00c - 0x004];
    void *msgMgr;
    char pad010[0x0d0 - 0x010];
    unsigned int flags;
    char pad0d4[0x7d8 - 0x0d4];
    void *queue;
    void *mutex;
};

struct BgDownloadCtx {
    struct Phonebook *pb;
};

extern const char msg_receiveFailed[] __asm__("s_08251930");
extern const char msg_numItemsFailed[] __asm__("s_08251984");
extern const char msg_mutexWaitFailed[] __asm__("s_082519dc");
extern const char msg_getIntFailed[] __asm__("s_08251a30");
extern const char msg_mallocFailed[] __asm__("s_08251a88");
extern const char msg_insertFailed[] __asm__("s_08251acc");
extern const char msg_mutexSignalFailed[] __asm__("s_08251b14");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MsgQueueReceive(void *q, void **msg) __asm__("FUN_08047adc");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_GetAsInteger(void *a, int idx, unsigned int *v) __asm__("FUN_08046df4");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
int sPhonebook_BckGrndDwnldStorage(struct Phonebook *pb, unsigned int storage, int flag) __asm__("FUN_08056cb4");
void PB_GcfMsgMgr_FinishBgDlCB(void) __asm__("FUN_08055ab8");

int Phonebook_BckGrndDwnldWorkerThread(struct Phonebook *pb) __asm__("FUN_080580a0");

int Phonebook_BckGrndDwnldWorkerThread(struct Phonebook *pb)
{
    int done = 0;
    int found = 0;
    void *arr = 0;
    unsigned int val = 0;
    unsigned int n = 0;
    unsigned int i;
    struct BgDownloadCtx *ctx;

    if (pb != 0) {
        do {
            if (StarRec_PAL_MsgQueueReceive(pb->queue, &arr) != 0) {
                done = 1;
                CDispatcher_SendError2Router(pb->owner, msg_receiveFailed);
            } else if (arr == 0) {
                done = 1;
            } else {
                if (GCFStrArray_GetNumOfItems(arr, &n) != 0)
                    CDispatcher_SendError2Router(pb->owner, msg_numItemsFailed);
                else if (n != 0) {
                    if (StarRec_PAL_MutexWait(pb->mutex) != 0)
                        CDispatcher_SendError2Router(pb->owner, msg_mutexWaitFailed);
                    else {
                        pb->flags |= 2;
                        for (i = 0; i < n; i++) {
                            if (GCFStrArray_GetAsInteger(arr, i, &val) != 0)
                                CDispatcher_SendError2Router(pb->owner, msg_getIntFailed);
                            else if (val <= 5 && sPhonebook_BckGrndDwnldStorage(pb, val, 1) == 1)
                                found = 1;
                        }
                        if (found == 1) {
                            ctx = internStarRec_PAL_malloc(4);
                            if (ctx == 0)
                                CDispatcher_SendError2Router(pb->owner, msg_mallocFailed);
                            else {
                                StarRec_PAL_memset(ctx, 0, 4);
                                ctx->pb = pb;
                                if (GCFMsgMgr_InsertEvent(pb->msgMgr, ctx, PB_GcfMsgMgr_FinishBgDlCB) != 0) {
                                    internStarRec_PAL_free(ctx);
                                    CDispatcher_SendError2Router(pb->owner, msg_insertFailed);
                                }
                            }
                        }
                        pb->flags &= ~2;
                        if (StarRec_PAL_MutexSignal(pb->mutex) != 0)
                            CDispatcher_SendError2Router(pb->owner, msg_mutexSignalFailed);
                    }
                }
                GCFStrArray_DeInit(&arr);
            }
        } while (done == 0);
    }
    return 0;
}
