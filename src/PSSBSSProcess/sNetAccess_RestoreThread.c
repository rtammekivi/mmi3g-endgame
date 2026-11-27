/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess {
    void *owner;
    char pad4[0x28 - 4];
    void *stateMutex;
    char pad2c[0x3c - 0x2c];
    void *sema;
    int restoreRunning;
    void *mutex;
    char pad48[0x5c - 0x48];
    void *io;
    char pad60[0x188 - 0x60];
    int state;
    char pad18c[0x53c - 0x18c];
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int sNetAccess_ReadIO(void *io, void *buf, int len, int *nread, int timeout) __asm__("FUN_081545b4");
int sNetAccess_WriteIO(void *io, const void *buf, int len, int *written) __asm__("FUN_08154600");
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_SemaWait(void *s) __asm__("FUN_08047dd0");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
void *StarRec_PAL_memmove(void *d, const void *s, int n) __asm__("FUN_08049340");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_atf[] __asm__("s_083479d0");
extern const char msg_readFailed[] __asm__("s_083479d8");
extern const char msg_writeFailed[] __asm__("s_08347a10");
extern const char msg_writeShort[] __asm__("s_08347a54");
extern const char str_ok[] __asm__("d_08346d49+11");
extern const char msg_mutexWait[] __asm__("s_08347a90");
extern const char str_result[] __asm__("s_08347acc");
extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_respFailed[] __asm__("s_08347aec");
extern const char msg_noResp[] __asm__("s_08347b28");
extern const char msg_mutexSignal[] __asm__("s_08347b68");
extern const char str_shutdown[] __asm__("s_08347ba8");
extern const char msg_timeout[] __asm__("s_08347bb4");
extern const char msg_tryWait[] __asm__("s_08347bf0");
extern const char str_resultSystemError[] __asm__("s_08347c30");

void *sNetAccess_RestoreThread(void *arg) __asm__("FUN_0814bdd4");

void *sNetAccess_RestoreThread(void *arg)
{
    char buf[65];
    char cmd[8];
    struct NetAccess *n = 0;
    int nread = 0;
    int written = 0;
    int err = 0;
    int ret = 0;
    int done = 0;
    int remain;
    int len = 0;
    int timeout;
    int left;
    int end;
    char *p;

    StarRec_PAL_memcpy(cmd, str_atf, 6);
    if (arg != 0) {
        n = arg;
        timeout = 500;
        do {
            if (sNetAccess_ReadIO(n->io, buf, 64, &nread, 10) != 0) {
                err = 1;
                CDispatcher_SendError2Router(n->owner, msg_readFailed);
                timeout = 0;
            } else
                timeout -= 10;
        } while (timeout > 0);
        if (err == 0) {
            remain = 64;
            left = StarRec_PAL_strlen(cmd);
            if (sNetAccess_WriteIO(n->io, cmd, left, &written) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_writeFailed);
                err = 1;
            } else if (left - written > 0) {
                CDispatcher_SendError2Router(n->owner, msg_writeShort);
                err = 1;
            } else {
                timeout = 500;
                ret = StarRec_PAL_SemaTryWait(n->sema);
                while (ret != 0 && !err && !done) {
                    if (ret == 1) {
                        if (sNetAccess_ReadIO(n->io, buf + len, remain, &nread, 10) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_readFailed);
                            err = 1;
                        } else {
                            end = len + nread;
                            if (nread > 0) {
                                buf[end] = 0;
                                p = StarRec_PAL_strstr(buf, str_ok);
                                if (p != 0) {
                                    end = buf + end - p - 4;
                                    if (end > 0) {
                                        StarRec_PAL_memmove(buf, p + 4, end);
                                        len = end;
                                    } else
                                        len = 0;
                                    done = 1;
                                    if (StarRec_PAL_MutexWait(n->mutex) != 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                        err = 1;
                                    } else {
                                        if (n->resp != 0) {
                                            if (sNetAccess_SendGCFResp(n, n->resp, str_result, str_resultOk) != 0) {
                                                err = 1;
                                                CDispatcher_SendError2Router(n->owner, msg_respFailed);
                                                internStarRec_PAL_free(n->resp);
                                                n->resp = 0;
                                            }
                                            n->resp = 0;
                                        } else
                                            CDispatcher_SendInfo2Router(n->owner, msg_noResp);
                                        if (StarRec_PAL_MutexSignal(n->mutex) != 0) {
                                            CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                            err = 1;
                                        }
                                    }
                                } else if (StarRec_PAL_strstr(buf, str_shutdown) != 0)
                                    err = 1;
                                else {
                                    if (end > 7) {
                                        len = end;
                                        StarRec_PAL_memmove(buf, buf + end - 7, 7);
                                        len = 7;
                                    } else
                                        len = end;
                                    remain = 64 - len;
                                }
                            }
                        }
                        if (done == 0)
                            if (timeout >= 0) {
                                timeout -= 10;
                                if (timeout < 0) {
                                    err = 1;
                                    CDispatcher_SendError2Router(n->owner, msg_timeout);
                                }
                            }
                        ret = StarRec_PAL_SemaTryWait(n->sema);
                    } else {
                        err = 1;
                        CDispatcher_SendError2Router(n->owner, msg_tryWait);
                    }
                }
            }
        }
        if (err != 0) {
            if (StarRec_PAL_MutexWait(n->mutex) != 0)
                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
            else {
                if (n->resp != 0) {
                    if (sNetAccess_SendGCFResp(n, n->resp, str_result, str_resultSystemError) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_respFailed);
                        internStarRec_PAL_free(n->resp);
                        n->resp = 0;
                    }
                    n->resp = 0;
                }
                if (StarRec_PAL_MutexSignal(n->mutex) != 0)
                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
            }
        }
    }
    if (ret == 1) {
        if (StarRec_PAL_MutexWait(n->stateMutex) != 0)
            CDispatcher_SendError2Router(n->owner, msg_mutexWait);
        else {
            n->state = 3;
            if (StarRec_PAL_MutexSignal(n->stateMutex) != 0)
                CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
        }
        StarRec_PAL_SemaWait(n->sema);
    }
    n->restoreRunning = 0;
    return arg;
}
