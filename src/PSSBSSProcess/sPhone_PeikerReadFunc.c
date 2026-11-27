/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneReadItem {
    char *data;
    int len;
};

struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct sPhone {
    void *owner;
    char pad04[0xc78 - 0x04];
    void *readQueue;
    int padc7c;
    struct sPhoneReadItem *readItem;
    int readPos;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int MsgQueue_GetStatus(void *queue, struct MsgQueueStatus *status) __asm__("FUN_08048428");
int MsgQueue_ReceiveMsg(void *queue, struct sPhoneReadItem **item) __asm__("FUN_08047adc");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_PeikerReadFunc(void *handle, void *buf, int size) __asm__("FUN_08133710");

extern const char msg_prInvalid[] __asm__("s_0832a4c4");
extern const char msg_prStatus[] __asm__("s_0832a4f0");
extern const char msg_prReceive[] __asm__("s_0832a528");
extern const char msg_prCopy[] __asm__("s_0832a560");

int sPhone_PeikerReadFunc(void *handle, void *buf, int size)
{
    int ret = 0;
    struct MsgQueueStatus status;
    struct sPhone *p;

    if (handle == 0)
        ret = -1;
    else {
        p = handle;
        if (buf == 0) {
            CDispatcher_SendError2Router(p->owner, msg_prInvalid);
            ret = -1;
        } else {
            if (p->readItem == 0) {
                if (MsgQueue_GetStatus(p->readQueue, &status) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_prStatus);
                    ret = -1;
                } else if (status.count > 0) {
                    if (MsgQueue_ReceiveMsg(p->readQueue, &p->readItem) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_prReceive);
                        ret = -1;
                    }
                } else
                    size = 0;
            }
            if (p->readItem != 0) {
                if (p->readPos + size > p->readItem->len)
                    size = p->readItem->len - p->readPos;
                if (StarRec_PAL_memcpy(buf, p->readItem->data + p->readPos, size) == 0) {
                    ret = -1;
                    CDispatcher_SendError2Router(p->owner, msg_prCopy);
                } else {
                    p->readPos += size;
                    if (p->readPos == p->readItem->len) {
                        internStarRec_PAL_free(p->readItem->data);
                        p->readItem->data = 0;
                        internStarRec_PAL_free(p->readItem);
                        p->readItem = 0;
                        p->readPos = 0;
                    }
                }
            }
            if (ret == 0)
                ret = size;
        }
    }
    return ret;
}
