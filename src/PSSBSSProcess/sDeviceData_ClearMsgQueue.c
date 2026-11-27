/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int max;
    int size;
};

struct DD {
    void *owner;
    char pad4[228];
    struct {
        void *mutex;
        void *queue;
    } mq;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int StarRec_PAL_MsgQueueReceive(void *q, void **msg) __asm__("FUN_08047adc");
int sDeviceData_DeleteMsgQueueData(struct DD *m, void **ppMsgQueueData) __asm__("FUN_0807b8e4");

extern const char msg_statusFailed[] __asm__("s_08288690");
extern const char msg_receiveFailed[] __asm__("s_082886d8");

int sDeviceData_ClearMsgQueue(struct DD *m) __asm__("FUN_0807b964");

int sDeviceData_ClearMsgQueue(struct DD *m)
{
    int ret = 1;
    struct MsgQueueStatus st;
    void *msg;

    memset(&st, 0, sizeof st);
    msg = 0;
    if (m == 0)
        ret = 5;
    else if (MsgQueue_GetStatus(m->mq.queue, &st) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_statusFailed);
    } else {
        while (st.count > 0 && ret == 1) {
            if (StarRec_PAL_MsgQueueReceive(m->mq.queue, &msg) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_receiveFailed);
            } else {
                sDeviceData_DeleteMsgQueueData(m, &msg);
                if (MsgQueue_GetStatus(m->mq.queue, &st) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_statusFailed);
                }
            }
        }
    }
    return ret;
}
