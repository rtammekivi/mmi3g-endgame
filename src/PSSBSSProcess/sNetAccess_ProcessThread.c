/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int pad4;
    int max;
};

struct NetAccess_Port {
    int open;
    int owned;
    char flag;
    char pad9[60 - 9];
};

struct NetAccess_Msg {
    void *data;
    int len;
};

struct RxBuf {
    unsigned int tick;
    unsigned int used;
    char buf[132];
};

struct RxLog {
    int pos;
    char buf[256];
};

struct NetAccess {
    void *owner;
    char pad4[0x10 - 0x04];
    void *stopSema;
    int running;
    void *mutex;
    char pad1c[0x5c - 0x1c];
    void *io;
    char pad60[0x180 - 0x60];
    unsigned int status;
    char pad184[0x3dc - 0x184];
    void *mux;
    char pad3e0[0x41c - 0x3e0];
    struct NetAccess_Port ports[4];
    char pad50c[0x510 - 0x50c];
    unsigned int nports;
    unsigned int nmux;
    unsigned int cur;
    char pad51c[0x544 - 0x51c];
    void *readResp[4];
    int readPending[4];
    void *queues[4];
    struct RxBuf rxb[4];
    char codec[4][21];
    void *codecMgr;
    void *eventMgr;
    struct RxLog log;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int EventMgr_Send(void *mgr, const char *name, const void *data, void *composeFunc) __asm__("FUN_080483b8");
int GCFStruct_AppendStringFV(void *resp, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int StarRec_PAL_MsgQueueReceive(void *q, struct NetAccess_Msg **msg) __asm__("FUN_08047adc");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen) __asm__("FUN_08049244");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int readTONetAccessIO(void *io, void *buf, int len, int *nread, int timeout) __asm__("FUN_081545b4");
void Sermux_Receive(void *mux, char *buf, unsigned int len) __asm__("FUN_0815cf18");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");
void sNetAccess_RecvSermuxPorts(struct NetAccess *n) __asm__("FUN_08151234");
void sNetAccess_OpenSermuxPorts(struct NetAccess *n) __asm__("FUN_081509e4");
void sNetAccess_PhonePower_eventDataComposeFunc(void) __asm__("FUN_08151b34");

extern const char str_data[] __asm__("s_083484a0");
extern const char str_error[] __asm__("s_083484ec");
extern const char str_readErrorNone[] __asm__("s_083484f4");
extern const char str_on[] __asm__("s_08347908");
extern const char ev_phonePower[] __asm__("s_083482b0");
extern const char msg_mutexWait[] __asm__("s_08348464");
extern const char msg_mutexSignal[] __asm__("s_08348540");
extern const char msg_readFailed[] __asm__("s_0834ba44");
extern const char msg_stopSignalled[] __asm__("s_0834ba7c");
extern const char msg_eventSend[] __asm__("s_0834bacc");
extern const char msg_queueFull[] __asm__("s_0834bb00");
extern const char msg_calloc[] __asm__("s_0834bb44");
extern const char msg_memcpy[] __asm__("s_0834bb80");
extern const char msg_sendMsg[] __asm__("s_0834bbbc");
extern const char msg_getStatus[] __asm__("s_0834bbf4");
extern const char msg_receiveMsg[] __asm__("s_0834bc30");
extern const char msg_encode[] __asm__("s_0834bc6c");
extern const char msg_append[] __asm__("s_0834bcac");
extern const char msg_sendResp[] __asm__("s_0834bcf0");
extern const char msg_semaTryWait[] __asm__("s_0834bd2c");

void *sNetAccess_ProcessThread(void *handle) __asm__("FUN_08151344");

void *sNetAccess_ProcessThread(void *handle)
{
    char buf[115];
    struct MsgQueueStatus status;
    struct NetAccess *n;
    struct NetAccess_Msg *msg;
    struct RxBuf *rx;
    int nread;
    int encLen;
    int err;
    int running;
    unsigned int i;
    unsigned int count;
    char *enc;
    int pos = 0;
    int len;
    int k;
    int r;
    unsigned int now;

    err = 0;
    nread = 0;
    msg = 0;
    n = 0;
    running = 0;
    enc = 0;
    encLen = 0;
    if (handle != 0) {
        n = handle;
        running = StarRec_PAL_SemaTryWait(n->stopSema);
        while (running != 0 && err == 0) {
            if (running == 1) {
                if (readTONetAccessIO(n->io, buf + pos, 115 - pos, &nread, 10) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_readFailed);
                    err = 1;
                } else {
                    if (nread < 0)
                        nread = 0;
                    k = 0;
                    len = nread + pos;
                    if (len > 0) {
                        struct RxLog *log = &n->log;

                        while (k < len) {
                            log->buf[log->pos] = buf[k++];
                            log->pos = (log->pos + 1) & 255;
                        }
                        running = StarRec_PAL_SemaTryWait(n->stopSema);
                        if (running != 0) {
                            if (n->nmux != 0)
                                Sermux_Receive(n->mux, buf, len);
                            else {
                                struct RxBuf *b = n->rxb;

                                StarRec_PAL_memcpy(b->buf + b->used, buf, len);
                                b->used += len;
                            }
                        } else
                            CDispatcher_SendInfo2Router(n->owner, msg_stopSignalled);
                    }
                    if (n->nmux != 0) {
                        if (n->nmux < n->cur)
                            sNetAccess_RecvSermuxPorts(n);
                        if (n->nmux >= n->cur) {
                            sNetAccess_OpenSermuxPorts(n);
                            if (n->nmux < n->cur) {
                                if (n->status == 2 || n->status == 3) {
                                    r = EventMgr_Send(n->eventMgr, ev_phonePower, str_on, sNetAccess_PhonePower_eventDataComposeFunc);
                                    if (r != 0 && r != 3) {
                                        CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                        err = 1;
                                    }
                                }
                                for (i = 0; i < n->nmux; i++) {
                                    n->rxb[i].used = 0;
                                    n->rxb[i].tick = StarRec_PAL_GetTickCount();
                                }
                            }
                        }
                    }
                    if (n->nmux != 0)
                        count = n->nports;
                    else
                        count = 1;
                    for (i = 0; i < count; i++) {
                        rx = &n->rxb[i];
                        if (rx->used != 0) {
                            now = StarRec_PAL_GetTickCount();
                            if (rx->used > 15 || now - rx->tick > 99) {
                                rx->buf[rx->used] = 0;
                                if (n->ports[i].open == 1) {
                                    MsgQueue_GetStatus(n->queues[i], &status);
                                    if (status.count >= status.max) {
                                        CDispatcher_SendError2Router(n->owner, msg_queueFull);
                                        StarRec_PAL_MsgQueueReceive(n->queues[i], &msg);
                                        internStarRec_PAL_free(msg->data);
                                        msg->data = 0;
                                        internStarRec_PAL_free(msg);
                                        msg = 0;
                                    } else if ((msg = internStarRec_PAL_calloc(1, sizeof(struct NetAccess_Msg))) == 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_calloc);
                                        err = 1;
                                    } else if ((msg->data = internStarRec_PAL_calloc(rx->used, 1)) == 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_calloc);
                                        err = 1;
                                    } else if (StarRec_PAL_memcpy(msg->data, rx->buf, rx->used) == 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_memcpy);
                                        err = 1;
                                    } else {
                                        msg->len = rx->used;
                                        if (MsgQueue_SendMsg(n->queues[i], msg, 256) != 0) {
                                            CDispatcher_SendError2Router(n->owner, msg_sendMsg);
                                            err = 1;
                                        }
                                    }
                                }
                                rx->tick = StarRec_PAL_GetTickCount();
                                rx->used = 0;
                            }
                        }
                        if (n->readPending[i] != 0) {
                            if (MsgQueue_GetStatus(n->queues[i], &status) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_getStatus);
                                GCFStruct_FreeGCFStruct(n->readResp[i]);
                                err = 1;
                            } else if (status.count > 0) {
                                if (StarRec_PAL_MsgQueueReceive(n->queues[i], &msg) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_receiveMsg);
                                    GCFStruct_FreeGCFStruct(n->readResp[i]);
                                    err = 1;
                                }
                                if (StarRec_StrCodecMgrEncode(n->codecMgr, n->codec[i], msg->data, msg->len, 0, &encLen) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_encode);
                                    err = 1;
                                } else if ((enc = internStarRec_PAL_calloc(encLen, 1)) == 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_calloc);
                                    err = 1;
                                } else if (StarRec_StrCodecMgrEncode(n->codecMgr, n->codec[i], msg->data, msg->len, enc, &encLen) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_encode);
                                    err = 1;
                                } else if (StarRec_PAL_MutexWait(n->mutex) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                    err = 1;
                                } else {
                                    enc[encLen - 1] = 0;
                                    if (GCFStruct_AppendStringFV(n->readResp[i], str_data, enc) != 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_append);
                                        err = 1;
                                    } else if (sNetAccess_SendGCFResp(n, n->readResp[i], str_error, str_readErrorNone) != 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_sendResp);
                                        err = 1;
                                    } else {
                                        internStarRec_PAL_free(msg->data);
                                        msg->data = 0;
                                        internStarRec_PAL_free(msg);
                                        msg = 0;
                                        internStarRec_PAL_free(enc);
                                        enc = 0;
                                        n->readResp[i] = 0;
                                        n->readPending[i] = 0;
                                    }
                                    if (StarRec_PAL_MutexSignal(n->mutex) != 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                        err = 1;
                                    }
                                }
                            }
                        }
                    }
                }
                if (running != 0)
                    running = StarRec_PAL_SemaTryWait(n->stopSema);
            } else {
                CDispatcher_SendError2Router(n->owner, msg_semaTryWait);
                err = 1;
            }
        }
        n->running = 0;
        if (err != 0) {
            if (n->nmux != 0)
                count = n->nmux;
            else
                count = 1;
            for (i = 0; i < count; i++) {
                if (n->readResp[i] != 0)
                    GCFStruct_FreeGCFStruct(n->readResp[i]);
            }
            if (msg != 0) {
                if (msg->data != 0) {
                    internStarRec_PAL_free(msg->data);
                    msg->data = 0;
                }
                internStarRec_PAL_free(msg);
                msg = 0;
            }
            if (enc != 0)
                internStarRec_PAL_free(enc);
        }
    }
    if (running == 1)
        err = StarRec_PAL_SemaWait(n->stopSema);
    return handle;
}
