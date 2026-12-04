/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcAddr {
    const char *name;
};

struct RcMsg {
    int type;
    int pad4;
    int seq;
    struct RcAddr *src;
};

struct RcBuf {
    char *data;
    int len;
};

struct GcfSrv {
    void *owner;
    char pad04[0x20 - 0x04];
    void *sema;
    char pad24[0x28 - 0x24];
    const char *writeName;
    const char *readName;
    char pad30[0x38 - 0x30];
    const char *hsName;
    char pad3c[0x44 - 0x3c];
    char hsTimer[0xa4 - 0x44];
    int hsPending;
    int hsSeq;
    char padac[0xb0 - 0xac];
    int readBusy;
    void *codecMgr;
    const char *codec;
    char padbc[0xc4 - 0xbc];
    void *readMutex;
    int seq;
    void *readQueue;
    char padd0[0xdc - 0xd0];
    int writeSeq;
    char timer[0x5a4 - 0xe0];
    int writePending;
};

struct RcEvent {
    const char *name;
    const char *resp;
    int (*fn)(struct GcfSrv *c, struct RcMsg *msg);
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out, int *outLen) __asm__("FUN_08047a34");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");
int RcssMsgHandleResp(struct GcfSrv *s, struct RcMsg *msg) __asm__("FUN_08107da0");
int sRemoteCtrl_SendGcfSrvMsg(struct GcfSrv *c) __asm__("FUN_080fd2bc");
int sRemoteCtrl_SendReadCall(struct GcfSrv *c) __asm__("FUN_080fe5c8");
int sRemoteCtrl_SendWriteCall(struct GcfSrv *c) __asm__("FUN_080ff074");
int sRemoteCtrl_ResponseCallback(void *handle, struct RcMsg *msg) __asm__("FUN_080ff544");

extern const struct RcEvent rcEvents[] __asm__("d_083a0908");
extern const char str_data[] __asm__("s_082edfb4");
extern const char str_error[] __asm__("s_082ede08");
extern const char str_readErrorNone[] __asm__("s_082ee304");
extern const char str_writeErrorNone[] __asm__("s_082ede10");
extern const char msg_rcInvalid[] __asm__("s_082ee1c8");
extern const char msg_rcType[] __asm__("s_082ee1fc");
extern const char msg_rcIgnored[] __asm__("s_082ee234");
extern const char msg_rbGetString[] __asm__("s_082ee280");
extern const char msg_rbGetIdent[] __asm__("s_082ee2c0");
extern const char msg_rbHandover[] __asm__("s_082ee314");
extern const char msg_rbMutexWait[] __asm__("s_082ee348");
extern const char msg_rbCalloc[] __asm__("s_082ee384");
extern const char msg_rbDecode[] __asm__("s_082ee3bc");
extern const char msg_rbSend[] __asm__("s_082ee3fc");
extern const char msg_rbMutexSignal[] __asm__("s_082ee434");
extern const char msg_rbReadCall[] __asm__("s_082ee474");
extern const char msg_rbSema[] __asm__("s_082ee4b0");
extern const char msg_rwGetIdent[] __asm__("s_082ee4f8");
extern const char msg_rwError[] __asm__("s_082ee53c");
extern const char msg_rcUnexpected[] __asm__("s_082ee570");

static __inline__ int sRemoteCtrl_RespBssRead(struct RcMsg *msg, void *handle)
{
    struct GcfSrv *c;
    int failed = 0;
    const char *error = 0;
    struct RcBuf *rb = 0;
    const char *data = 0;

    if (handle == 0)
        return 1;
    c = handle;
    if (GCFStruct_GetString(msg, str_data, &data) != 0) {
        CDispatcher_SendError2Router(c->owner, msg_rbGetString);
        failed = 1;
    } else if (GCFStruct_GetIdentifier(msg, str_error, &error) != 0) {
        CDispatcher_SendError2Router(c->owner, msg_rbGetIdent);
        failed = 1;
    } else if (StarRec_PAL_strcmp(error, str_readErrorNone) != 0) {
        CDispatcher_SendError2Router(c->owner, msg_rbHandover);
        failed = 1;
    } else if (StarRec_PAL_MutexWait(c->readMutex) != 0) {
        CDispatcher_SendError2Router(c->owner, msg_rbMutexWait);
        failed = 1;
    } else {
        rb = internStarRec_PAL_calloc(1, sizeof *rb);
        if (rb == 0) {
            CDispatcher_SendError2Router(c->owner, msg_rbCalloc);
            failed = 1;
        } else if (StarRec_StrCodecMgrDecode(c->codecMgr, c->codec, data, StarRec_PAL_strlen(data), 0, &rb->len) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_rbDecode);
            failed = 1;
        } else if ((rb->data = internStarRec_PAL_calloc(rb->len, 1)) == 0) {
            CDispatcher_SendError2Router(c->owner, msg_rbCalloc);
            failed = 1;
        } else if (StarRec_StrCodecMgrDecode(c->codecMgr, c->codec, data, StarRec_PAL_strlen(data), rb->data, &rb->len) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_rbDecode);
            failed = 1;
        } else if (MsgQueue_SendMsg(c->readQueue, rb, 256) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_rbSend);
            failed = 1;
        }
        if (StarRec_PAL_MutexSignal(c->readMutex) != 0) {
            if (c != 0)
                CDispatcher_SendError2Router(c->owner, msg_rbMutexSignal);
            failed = 1;
        }
    }
    if (c->readBusy == 0 && msg->seq == c->seq - 1 && sRemoteCtrl_SendReadCall(c) != 0) {
        if (c != 0)
            CDispatcher_SendError2Router(c->owner, msg_rbReadCall);
        failed = 1;
    }
    if (StarRec_PAL_SemaSignal(c->sema) != 0) {
        if (c != 0)
            CDispatcher_SendError2Router(c->owner, msg_rbSema);
        failed = 1;
    }
    if (failed != 0) {
        if (rb != 0) {
            if (rb->data != 0) {
                internStarRec_PAL_free(rb->data);
                rb->data = 0;
            }
            internStarRec_PAL_free(rb);
        }
    }
    return failed;
}

static __inline__ int sRemoteCtrl_RespBssWrite(struct RcMsg *msg, void *handle)
{
    struct GcfSrv *c = 0;
    const char *error = 0;

    if (handle == 0)
        return 1;
    c = handle;
    if (c->writePending == 0 || msg->seq != c->writeSeq)
        return 1;
    Timer_Start(c->timer, 0);
    if (GCFStruct_GetIdentifier(msg, str_error, &error) != 0)
        CDispatcher_SendError2Router(c->owner, msg_rwGetIdent);
    else if (StarRec_PAL_strcmp(error, str_writeErrorNone) != 0)
        CDispatcher_SendError2Router(c->owner, msg_rwError);
    c->writePending = 0;
    sRemoteCtrl_SendWriteCall(c);
    return 0;
}

int sRemoteCtrl_ResponseCallback(void *handle, struct RcMsg *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    const struct RcEvent *e;
    char buf[200];

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_rcInvalid);
            failed = 1;
        } else if (msg->type != 2) {
            CDispatcher_SendError2Router(c->owner, msg_rcType);
            failed = 1;
        } else if (c->hsName != 0 && StarRec_PAL_strncmp(msg->src->name, c->hsName, StarRec_PAL_strlen(c->hsName)) == 0) {
            if (c->hsPending == 0 || msg->seq != c->hsSeq) {
                CDispatcher_SendInfo2Router(c->owner, msg_rcIgnored);
            } else {
                c->hsPending = 0;
                Timer_Start(c->hsTimer, 0);
                RcssMsgHandleResp(c, msg);
                sRemoteCtrl_SendGcfSrvMsg(c);
            }
        } else if (c->readName != 0 && StarRec_PAL_strcmp(msg->src->name, c->readName) == 0) {
            sRemoteCtrl_RespBssRead(msg, c);
        } else if (c->writeName != 0 && StarRec_PAL_strcmp(msg->src->name, c->writeName) == 0) {
            sRemoteCtrl_RespBssWrite(msg, c);
        } else {
            failed = 1;
            for (e = rcEvents; e->name != 0 || e->resp != 0 || e->fn != 0; e++) {
                if (e->resp != 0 && StarRec_PAL_strcmp(msg->src->name, e->resp) == 0) {
                    if (e->fn != 0)
                        e->fn(c, msg);
                    failed = 0;
                    break;
                }
            }
            if (failed != 0) {
                StarRec_PAL_sprintf(buf, msg_rcUnexpected, msg->src->name);
                if (c != 0)
                    CDispatcher_SendInfo2Router(c->owner, buf);
                failed = 0;
            }
        }
    }
    return failed;
}
