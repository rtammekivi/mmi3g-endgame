/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct NetAccess_Update {
    struct GCFStruct *resp;
    int len;
    char data[0x108 - 8];
};

struct NetAccess {
    void *owner;
    char pad4[0x28 - 4];
    void *readMutex;
    char pad2c[0x30 - 0x2c];
    void *updThreadSema;
    int updThreadRunning;
    char pad38[0x5c - 0x38];
    void *io;
    char pad60[0x90 - 0x60];
    void *nad;
    char pad94[0x16c - 0x94];
    const char *nadInfo;
    const char *hwRevision;
    char pad174[0x1a4 - 0x174];
    void *updSema;
    unsigned int updSize;
    int updRead;
    int updCur;
    struct NetAccess_Update upd[2];
    int updAborted;
    int updDone;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int StarRec_PAL_memcmp(const void *a, const void *b, int n) __asm__("FUN_080492ec");
int sNetAccess_ReadIO(void *io, void *buf, int len, int *nread, int timeout) __asm__("FUN_081545b4");
int sNetAccess_WriteIO(void *io, const void *buf, int len, int *written) __asm__("FUN_08154600");
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
int StarRec_PAL_SemaWait(void *s) __asm__("FUN_08047dd0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *StarRec_PAL_memmove(void *d, const void *s, int n) __asm__("FUN_08049340");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_NADWakeup(void *nad) __asm__("FUN_08047708");
int StarRec_PAL_NADGetPowerState(void *nad) __asm__("FUN_08047468");
int StarRec_PAL_NADEnableOutputs(void *nad, int enable) __asm__("FUN_0804775c");
int sNetAccess_resetNAD(struct NetAccess *n, unsigned int delay) __asm__("FUN_0814bb9c");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_sfdl[] __asm__("s_08347c50");
extern const char msg_mutexWait[] __asm__("s_08347c5c");
extern const char msg_enableOutputs[] __asm__("s_08347c98");
extern const char msg_wakeup[] __asm__("s_08347ce8");
extern const char msg_mutexSignal[] __asm__("s_08347d2c");
extern const char msg_writeFailed[] __asm__("s_08347d6c");
extern const char msg_writeShort[] __asm__("s_08347db0");
extern const char msg_readFailed[] __asm__("s_08347dec");
extern const char str_ok[] __asm__("d_08347e23+1");
extern const char msg_respFailed[] __asm__("s_08347e28");
extern const char msg_noStartResp[] __asm__("s_08347e60");
extern const char str_shutdown[] __asm__("s_08347ba8");
extern const char str_hw001[] __asm__("d_08347ea5+3");
extern const char str_hw002[] __asm__("d_08347ea5+7");
extern const char tag_fw[] __asm__("d_08347ea5+11");
extern const char str_nadTag[] __asm__("d_08347ea5+15");
extern const char msg_noAnswerResp[] __asm__("s_08347eb8");
extern const char msg_tryWait[] __asm__("s_08347ef8");
extern const char str_result[] __asm__("s_08347acc");
extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char str_resultSystemError[] __asm__("s_08347c30");

int sNetAccess_UpdateThread(void *arg) __asm__("FUN_0814c194");

int sNetAccess_UpdateThread(void *arg)
{
    char buf[36];
    char cmd[12];
    char tag[4];
    int err;
    int result;
    int ret;
    int count;
    int written;
    int nread;
    int cmdlen;
    int remain;
    int i;
    int timeout;
    int len;
    int state;
    struct NetAccess *n;
    int left;
    char *p;
    const char *res;
    void *sema;

    ret = 0;
    count = 0;
    len = 0;
    nread = 0;
    written = 0;
    err = 0;
    result = 0;
    n = 0;
    StarRec_PAL_memcpy(cmd, str_sfdl, 9);
    if (arg != 0) {
        n = arg;
        n->updAborted = 1;
        if (StarRec_PAL_MutexWait(n->readMutex) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_mutexWait);
            err = 1;
        } else {
            if (sNetAccess_resetNAD(n, 10) == 0) {
                if (StarRec_PAL_NADWakeup(n->nad) == 0) {
                    if (StarRec_PAL_NADGetPowerState(n->nad) == 1) {
                        if (StarRec_PAL_NADEnableOutputs(n->nad, 0) != 0)
                            CDispatcher_SendInfo2Router(n->owner, msg_enableOutputs);
                        err = 1;
                    }
                } else
                    CDispatcher_SendInfo2Router(n->owner, msg_wakeup);
            } else
                err = 1;
            if (StarRec_PAL_MutexSignal(n->readMutex) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                err = 1;
            }
        }
        if (err == 0) {
            StarRec_PAL_msleep(1000);
            state = 1;
            remain = 32;
            cmdlen = StarRec_PAL_strlen(cmd);
            if (sNetAccess_WriteIO(n->io, cmd, cmdlen, &written) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_writeFailed);
                err = 1;
            } else if (cmdlen - written > 0) {
                CDispatcher_SendError2Router(n->owner, msg_writeShort);
                err = 1;
            } else {
                timeout = 10000;
                ret = StarRec_PAL_SemaTryWait(n->updThreadSema);
                while ((ret != 0) & !err) {
                    if (ret == 1) {
                        if (sNetAccess_ReadIO(n->io, buf + len, remain, &nread, 10) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_readFailed);
                            err = 1;
                        } else {
                            ret = len + nread;
                            if (nread > 0) {
                                switch (state) {
                                case 1:
                                    buf[ret] = 0;
                                    p = StarRec_PAL_strstr(buf, str_ok);
                                    if (p != 0) {
                                        left = buf + ret - p - 3;
                                        len = 0;
                                        if (left > 0) {
                                            StarRec_PAL_memmove(buf, p + 3, left);
                                            len = left;
                                        }
                                        remain = 1;
                                        left = StarRec_PAL_SemaTryWait(n->updSema);
                                        if (left == 0) {
                                            n->updRead = 1 - n->updRead;
                                            if (n->upd[n->updRead].resp != 0) {
                                                if (sNetAccess_SendGCFResp(n, n->upd[n->updRead].resp, str_result, str_resultOk) != 0) {
                                                    err = 1;
                                                    CDispatcher_SendError2Router(n->owner, msg_respFailed);
                                                    internStarRec_PAL_free(n->upd[n->updRead].resp);
                                                }
                                                state = 2;
                                                n->upd[n->updRead].resp = 0;
                                                timeout = 10000;
                                            } else {
                                                CDispatcher_SendError2Router(n->owner, msg_noStartResp);
                                                err = 1;
                                            }
                                        }
                                    } else if (StarRec_PAL_strstr(buf, str_shutdown) != 0)
                                        err = 1;
                                    else {
                                        len = ret;
                                        if (ret > 7) {
                                            StarRec_PAL_memmove(buf, buf + ret - 7, 7);
                                            len = 7;
                                        }
                                        remain = 32 - len;
                                    }
                                    break;
                                case 2:
                                    for (i = 0; i < ret; i++) {
                                        switch (buf[i]) {
                                        case 1:
                                            if (n->updDone != 1) {
                                                if (StarRec_PAL_SemaWait(n->updSema) != 0)
                                                    err = 1;
                                                else {
                                                    n->updRead = 1 - n->updRead;
                                                    if (n->upd[n->updRead].len != 0) {
                                                        if (sNetAccess_WriteIO(n->io, n->upd[n->updRead].data, n->upd[n->updRead].len, &written) != 0)
                                                            CDispatcher_SendError2Router(n->owner, msg_writeFailed);
                                                        else if (cmdlen - written > 0)
                                                            CDispatcher_SendError2Router(n->owner, msg_writeShort);
                                                        else {
                                                            count++;
                                                            if (count == 5 && n->hwRevision != 0
                                                                && (StarRec_PAL_strcmp(n->hwRevision, str_hw001) == 0
                                                                    || StarRec_PAL_strcmp(n->hwRevision, str_hw002) == 0)) {
                                                                StarRec_PAL_memcpy(tag, tag_fw, 4);
                                                                if (StarRec_PAL_memcmp(tag, n->upd[n->updRead].data + 9, 4) == 0
                                                                    && n->nadInfo != 0
                                                                    && StarRec_PAL_strstr(n->nadInfo, str_nadTag) == 0)
                                                                    result = 1;
                                                            }
                                                            n->updSize -= n->upd[n->updRead].len;
                                                            if (n->updSize == 0)
                                                                n->updDone = 1;
                                                        }
                                                    }
                                                    if (n->upd[n->updRead].resp != 0) {
                                                        if (sNetAccess_SendGCFResp(n, n->upd[n->updRead].resp, str_result, str_resultOk) != 0) {
                                                            err = 1;
                                                            CDispatcher_SendError2Router(n->owner, msg_respFailed);
                                                            internStarRec_PAL_free(n->upd[n->updRead].resp);
                                                        }
                                                        n->upd[n->updRead].resp = 0;
                                                    } else {
                                                        CDispatcher_SendInfo2Router(n->owner, msg_noAnswerResp);
                                                        err = 1;
                                                    }
                                                    timeout = 10000;
                                                }
                                            }
                                            break;
                                        case 2:
                                            if (sNetAccess_WriteIO(n->io, n->upd[n->updRead].data, n->upd[n->updRead].len, &written) != 0)
                                                CDispatcher_SendError2Router(n->owner, msg_writeFailed);
                                            else if (cmdlen - written > 0)
                                                CDispatcher_SendError2Router(n->owner, msg_writeShort);
                                            timeout = 10000;
                                            break;
                                        case 3:
                                            n->updSize = 0;
                                            err = 1;
                                            break;
                                        case 4:
                                            timeout = 10000;
                                            break;
                                        }
                                    }
                                    len = 0;
                                    remain = 1;
                                    break;
                                default:
                                    err = 1;
                                }
                            }
                        }
                        if (n->updDone == 0)
                            if (timeout > 0) {
                                timeout -= 10;
                                if (timeout <= 0)
                                    err = 1;
                            }
                        ret = StarRec_PAL_SemaTryWait(n->updThreadSema);
                    } else {
                        err = 1;
                        CDispatcher_SendError2Router(n->owner, msg_tryWait);
                    }
                }
            }
        } else
            ret = StarRec_PAL_SemaTryWait(n->updThreadSema);
        if (err != 0) {
            n->updDone = 0;
            n->updAborted = 0;
        }
        if ((sema = n->updSema) != 0)
            for (;;) {
                if (StarRec_PAL_SemaTryWait(sema) != 0)
                    break;
                if (n->updDone == 1)
                    res = str_resultOk;
                else
                    res = str_resultSystemError;
                n->updRead = 1 - n->updRead;
                if (n->upd[n->updRead].resp != 0) {
                    if (sNetAccess_SendGCFResp(n, n->upd[n->updRead].resp, str_result, res) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_respFailed);
                        internStarRec_PAL_free(n->upd[n->updRead].resp);
                    }
                    n->upd[n->updRead].resp = 0;
                }
                sema = n->updSema;
            }
    }
    if (ret == 1)
        StarRec_PAL_SemaWait(n->updThreadSema);
    n->updThreadRunning = 0;
    {
        int a, b;
        a = b + count;
        b = a;
    }
    return result;
}
