/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DnlItem {
    char *data;
    int len;
};

struct GcfSrv {
    void *owner;
    char pad4[0x3c - 4];
    void *mutex;
    char pad40[0x50 - 0x40];
    char readQueue[0xa4 - 0x50];
    int waiting;
    char padA8[0xd8 - 0xa8];
    void *writeMutex;
    char padDc[0x348 - 0xdc];
    char dnlQueue[0x5d4 - 0x348];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int MsgQ_Get(void *q, void *msg) __asm__("FUN_081595b4");

extern const char msg_daMutexWait[] __asm__("s_082ec934");
extern const char msg_daMutexSignal[] __asm__("s_082ec970");
extern const char msg_sgsMutexWait[] __asm__("s_082ebbdc");
extern const char msg_sgsMutexSignal[] __asm__("s_082ebca8");

int RemoteCtrl_DownloadAbort(void *pv) __asm__("FUN_080fddec");

int RemoteCtrl_DownloadAbort(void *pv)
{
    struct GcfSrv *c = 0;
    int failed = 1;
    void *gcf = 0;
    struct DnlItem item;

    StarRec_PAL_memset(&item, 0, sizeof item);
    if (pv == 0) {
        failed = pv == 0;
    } else {
        c = pv;
        if (StarRec_PAL_MutexWait(c->writeMutex) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_daMutexWait);
        } else {
            while (MsgQ_Get(c->dnlQueue, &item) != 0) {
                failed = 0;
                if (item.data != 0) {
                    internStarRec_PAL_free(item.data);
                    item.data = 0;
                }
            }
            if (StarRec_PAL_MutexSignal(c->writeMutex) != 0) {
                if (c != 0)
                    CDispatcher_SendError2Router(c->owner, msg_daMutexSignal);
                failed = 1;
            }
        }
        if (failed && item.data != 0)
            internStarRec_PAL_free(item.data);
        if (StarRec_PAL_MutexWait(c->mutex) != 0) {
            if (c != 0)
                CDispatcher_SendError2Router(c->owner, msg_sgsMutexWait);
            failed = 1;
        } else {
            c->waiting = 0;
            while (MsgQ_Get(c->readQueue, &gcf) != 0) {
                failed = 0;
                if (gcf != 0) {
                    GCFStruct_FreeGCFStruct(gcf);
                    gcf = 0;
                }
            }
            if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                if (c != 0)
                    CDispatcher_SendError2Router(c->owner, msg_sgsMutexSignal);
                failed = 1;
            }
        }
    }
    return failed == 0;
}
