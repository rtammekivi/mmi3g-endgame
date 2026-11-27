/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int max;
    int size;
};

struct PB {
    void *owner;
    char pad4[888];
    struct {
        void *mutex;
        void *queue;
    } mq;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int StarRec_PAL_MsgQueueReceive(void *q, void **msg) __asm__("FUN_08047adc");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");

extern const char msg_statusFailed[] __asm__("s_0824c168");
extern const char msg_receiveFailed[] __asm__("s_0824c1b0");

int sPhonebook_ClearMsgQueue(struct PB *m) __asm__("FUN_08053018");

int sPhonebook_ClearMsgQueue(struct PB *m)
{
    int ret = 1;
    struct MsgQueueStatus st;
    void *msg;
    int r;

    memset(&st, 0, sizeof st);
    msg = 0;
    if (m == 0)
        ret = 5;
    else if (MsgQueue_GetStatus(m->mq.queue, &st) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_statusFailed);
    } else {
        while (st.count > 0 && ret == 1) {
            r = StarRec_PAL_MsgQueueReceive(m->mq.queue, &msg);
            if (r != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_receiveFailed);
            } else {
                if (msg != 0) {
                    StarRec_PAL_MemFree(msg);
                    msg = 0;
                }
                if (MsgQueue_GetStatus(m->mq.queue, &st) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_statusFailed);
                }
            }
        }
    }
    return ret;
}
