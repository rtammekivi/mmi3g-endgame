/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sSimService {
    void *owner;
    char pad04[0x20];
    int readHandle;
    char pad28[0x04];
    const char *readDst;
    char pad30[0x1c];
    char *readBuf;
    int readSize;
    int readPos;
    void *mutex;
    int readPending;
};

int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int sSimService_SendReadCall(struct sSimService *s, int handle, const char *dst) __asm__("FUN_08156350");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_invalidParam[] __asm__("s_0834f660");
extern const char msg_mutexWaitFailed[] __asm__("s_0834f694");
extern const char msg_readCallFailed[] __asm__("s_0834f6d4");
extern const char msg_memcpyFailed[] __asm__("s_0834f718");
extern const char msg_mutexSignalFailed[] __asm__("s_0834f754");

int sSimService_SIMClientRead(struct sSimService *s, char *buf, int len) __asm__("FUN_08156608");

int sSimService_SIMClientRead(struct sSimService *handle, char *buf, int len)
{
    struct sSimService *s;
    int ret = 0;

    if (handle == 0)
        ret = -1;
    else if (s = handle, buf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_invalidParam);
        ret = -1;
    } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_mutexWaitFailed);
        ret = -1;
    } else {
        if (s->readBuf == 0) {
            if (s->readPending == 0) {
                if (sSimService_SendReadCall(s, s->readHandle, s->readDst) != 0) {
                    ret = -1;
                    CDispatcher_SendError2Router(s->owner, msg_readCallFailed);
                } else
                    s->readPending = 1;
            }
            len = 0;
        } else {
            if (s->readPos + len > s->readSize)
                len = s->readSize - s->readPos;
            if (StarRec_PAL_memcpy(buf, s->readBuf + s->readPos, len) == 0) {
                ret = -1;
                CDispatcher_SendError2Router(s->owner, msg_memcpyFailed);
            } else {
                s->readPos += len;
                if (s->readPos == s->readSize) {
                    internStarRec_PAL_free(s->readBuf);
                    s->readBuf = 0;
                    s->readSize = 0;
                    s->readPos = 0;
                    s->readPending = 0;
                }
            }
        }
        if (ret == 0) {
            if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_mutexSignalFailed);
                ret = -1;
            } else
                ret = len;
        }
    }
    return ret;
}
