/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcMsg {
    char *data;
    int len;
};

struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct GcfSrv {
    void *owner;
    char pad4[0xc4 - 4];
    void *mutex;
    int padc8;
    void *mq;
    int pos;
    struct RcMsg *cur;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int MsgQueue_ReceiveMsg(void *mq, struct RcMsg **msg) __asm__("FUN_08047adc");
int sRemoteCtrl_ReadFunc(void *handle, void *buf, int size) __asm__("FUN_080fdf20");

extern const char msg_rdInvalid[] __asm__("s_082ec9b0");
extern const char msg_rdMutexWait[] __asm__("s_082ec9dc");
extern const char msg_rdGetStatus[] __asm__("s_082eca14");
extern const char msg_rdReceive[] __asm__("s_082eca4c");
extern const char msg_rdMemcpy[] __asm__("s_082eca84");
extern const char msg_rdMutexSignal[] __asm__("s_082ecabc");

int sRemoteCtrl_ReadFunc(void *handle, void *buf, int size)
{
    int ret = 0;
    struct GcfSrv *c;
    struct MsgQueueStatus st;

    if (handle == 0) {
        ret = -1;
    } else {
        c = handle;
        if (buf == 0) {
            CDispatcher_SendError2Router(c->owner, msg_rdInvalid);
            ret = -1;
        } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_rdMutexWait);
            ret = -1;
        } else {
            if (c->cur == 0) {
                if (MsgQueue_GetStatus(c->mq, &st) != 0) {
                    ret = -1;
                    CDispatcher_SendError2Router(c->owner, msg_rdGetStatus);
                } else if (st.count > 0) {
                    if (MsgQueue_ReceiveMsg(c->mq, &c->cur) != 0) {
                        ret = -1;
                        CDispatcher_SendError2Router(c->owner, msg_rdReceive);
                    }
                    c->pos = 0;
                } else {
                    size = 0;
                }
            }
            if (c->cur != 0) {
                if (c->pos + size > c->cur->len)
                    size = c->cur->len - c->pos;
                if (StarRec_PAL_memcpy(buf, c->cur->data + c->pos, size) == 0) {
                    ret = -1;
                    CDispatcher_SendError2Router(c->owner, msg_rdMemcpy);
                } else {
                    c->pos += size;
                    if (c->pos == c->cur->len) {
                        internStarRec_PAL_free(c->cur->data);
                        c->cur->data = 0;
                        internStarRec_PAL_free(c->cur);
                        c->cur = 0;
                        c->pos = 0;
                    }
                }
            }
            if (ret == 0) {
                ret = size;
                if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                    CDispatcher_SendError2Router(c->owner, msg_rdMutexSignal);
                    ret = -1;
                }
            }
        }
    }
    return ret;
}
