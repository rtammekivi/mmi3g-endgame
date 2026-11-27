/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcMsg {
    void *data;
    unsigned int len;
};

struct RcSrv {
    void *owner;
    char pad4[0xd8 - 4];
    void *mutex;
    char padDc[0xec - 0xdc];
    char queue[0x348 - 0xec];
    char dnlQueue[4];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int MsgQ_Put(void *q, const void *msg) __asm__("FUN_08159514");
int sRemoteCtrl_Flush(struct RcSrv *s) __asm__("FUN_080ff074");
int RemoteCtrl_WriteFuncExt(struct RcSrv *s, const void *data, unsigned int len, int dnl) __asm__("FUN_080ff3c8");
int RemoteCtrl_WriteFunc(struct RcSrv *s, const void *data, unsigned int len) __asm__("FUN_080ff52c");

extern const char msg_wfNoData[] __asm__("s_082ee040");
extern const char msg_wfMutexWait[] __asm__("s_082ee074");
extern const char msg_wfCalloc[] __asm__("s_082ee0b0");
extern const char msg_wfMemcpy[] __asm__("s_082ee0e8");
extern const char msg_wfDnlQueue[] __asm__("s_082ee124");
extern const char msg_wfQueue[] __asm__("s_082ee158");
extern const char msg_wfMutexSignal[] __asm__("s_082ee188");

int RemoteCtrl_WriteFuncExt(struct RcSrv *s, const void *data, unsigned int len, int dnl)
{
    int ret = -1;
    int failed = 0;
    struct RcMsg msg;

    StarRec_PAL_memset(&msg, 0, 8);
    if (s != 0) {
        if (data == 0) {
            CDispatcher_SendError2Router(s->owner, msg_wfNoData);
            failed = 1;
        } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_wfMutexWait);
            failed = 1;
        } else {
            msg.data = internStarRec_PAL_calloc(len, 1);
            if (msg.data == 0) {
                failed = 1;
                CDispatcher_SendError2Router(s->owner, msg_wfCalloc);
            } else {
                msg.len = len;
                if (StarRec_PAL_memcpy(msg.data, data, len) == 0) {
                    failed = 1;
                    CDispatcher_SendError2Router(s->owner, msg_wfMemcpy);
                } else if (dnl != 0) {
                    if (MsgQ_Put(s->dnlQueue, &msg) != 0) {
                        CDispatcher_SendError2Router(s->owner, msg_wfDnlQueue);
                        failed = 1;
                        internStarRec_PAL_free(msg.data);
                    }
                } else if (MsgQ_Put(s->queue, &msg) != 0) {
                    CDispatcher_SendError2Router(s->owner, msg_wfQueue);
                    failed = 1;
                    internStarRec_PAL_free(msg.data);
                }
                msg.data = 0;
            }
            if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_wfMutexSignal);
                failed = 1;
            }
        }
        if (failed != 0) {
            if (msg.data != 0)
                internStarRec_PAL_free(msg.data);
        } else {
            ret = len;
            sRemoteCtrl_Flush(s);
        }
    }
    return ret;
}

int RemoteCtrl_WriteFunc(struct RcSrv *s, const void *data, unsigned int len)
{
    return RemoteCtrl_WriteFuncExt(s, data, len, 0);
}
