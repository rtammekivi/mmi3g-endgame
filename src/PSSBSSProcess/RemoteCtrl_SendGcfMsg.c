/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFAddr {
    const char *name;
};

struct GCFStruct {
    int type;
    int pad4;
    int seq;
    struct GCFAddr *src;
    struct GCFAddr *dst;
};

struct GcfSrv {
    void *owner;
    char pad4[0x38 - 4];
    const char *srvName;
    void *mutex;
    int pad40;
    char timer[0x50 - 0x44];
    char queue[0xa4 - 0x50];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, struct GCFStruct *gcf) __asm__("FUN_08048134");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int MsgQ_Put(void *q, const void *msg) __asm__("FUN_08159514");
int sRemoteCtrl_SendGcfSrvMsg(struct GcfSrv *c) __asm__("FUN_080fd2bc");
int RemoteCtrl_SendGcfMsg(struct GcfSrv *c, struct GCFStruct *gcf) __asm__("FUN_080fd3e0");

extern const char msg_sgmInvalid[] __asm__("s_082ebce8");
extern const char msg_sgmMutexWait[] __asm__("s_082ebd14");
extern const char msg_sgmMsgQ[] __asm__("s_082ebd50");
extern const char msg_sgmMutexSignal[] __asm__("s_082ebd80");
extern const char msg_sgmSend[] __asm__("s_082ebdbc");

int RemoteCtrl_SendGcfMsg(struct GcfSrv *c, struct GCFStruct *gcf)
{
    int failed = 0;

    if (c == 0) {
        failed = 1;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(c->owner, msg_sgmInvalid);
        failed = 1;
    } else if (c->srvName != 0 && StarRec_PAL_strncmp(gcf->dst->name, c->srvName, StarRec_PAL_strlen(c->srvName)) == 0) {
        if (StarRec_PAL_MutexWait(c->mutex) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_sgmMutexWait);
            failed = 1;
        } else {
            if (MsgQ_Put(c->queue, &gcf) != 0) {
                failed = 1;
                CDispatcher_SendError2Router(c->owner, msg_sgmMsgQ);
            }
            if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                CDispatcher_SendError2Router(c->owner, msg_sgmMutexSignal);
                failed = 1;
            }
        }
        if (failed == 0)
            sRemoteCtrl_SendGcfSrvMsg(c);
    } else if (CDispatcher_SendGCFStruct2Router(c->owner, gcf) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(c->owner, msg_sgmSend);
        if (gcf != 0) {
            GCFStruct_FreeGCFStruct(gcf);
            gcf = 0;
        }
    }
    return failed == 0;
}
