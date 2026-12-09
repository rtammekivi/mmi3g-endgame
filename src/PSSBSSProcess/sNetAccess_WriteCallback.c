/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxPort {
    int id;
    int open;
    char name[48];
    void *queue;
};

struct NetAccess {
    void *owner;
    char pad04[0x28 - 0x04];
    void *ioMutex;
    char pad2c[0x54 - 0x2c];
    void *escMutex;
    char pad58[0x5c - 0x58];
    void *io;
    char pad60[0x180 - 0x60];
    int status;
    char pad184[0x18c - 0x184];
    int power;
    char pad190[0x3e0 - 0x190];
    struct SermuxPort port[5];
    char pad50c[0x514 - 0x50c];
    int escEnabled;
    char pad518[0x520 - 0x518];
    int escPort;
    char pad524[0x528 - 0x524];
    unsigned int lastTick;
    unsigned int escCount;
    unsigned int escTicks[3];
    char pad53c[0x7f8 - 0x53c];
    void *codecMgr;
};

struct NetAccess_Call {
    int type;
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out, unsigned int *outLen) __asm__("FUN_08047a34");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void sNetAccess_XmitSermuxPort(struct NetAccess *n, int port, const void *data, int len) __asm__("FUN_08150b1c");
int writeNetAccessIO(void *io, const void *buf, int len, int *written) __asm__("FUN_08154600");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_writeErrorNone[] __asm__("s_0834b494");
extern const char esc_seq[3] __asm__("s_0834b4a5");
extern const char msg_invalidMsg[] __asm__("s_0834b4a8");
extern const char msg_badType[] __asm__("s_0834b4d8");
extern const char msg_respFailed[] __asm__("s_0834b50c");
extern const char msg_mutexWait[] __asm__("s_0834b550");
extern const char msg_powerOff[] __asm__("s_0834b58c");
extern const char str_writeErrorPhoneOff[] __asm__("s_0834b5bc");
extern const char msg_update[] __asm__("s_0834b5d4");
extern const char str_handle[] __asm__("s_083480c0");
extern const char msg_getInteger[] __asm__("s_0834b60c");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char msg_portNotOpen[] __asm__("s_0834b650");
extern const char str_writeErrorNotOpen[] __asm__("s_0834b67c");
extern const char msg_portNotConnected[] __asm__("s_0834b694");
extern const char str_data[] __asm__("s_083484a0");
extern const char msg_getData[] __asm__("s_0834b6c4");
extern const char str_codec[] __asm__("s_0834872c");
extern const char msg_getCodec[] __asm__("s_0834b704");
extern const char str_writeErrorDefault[] __asm__("s_0834b744");
extern const char msg_callocFailed[] __asm__("s_0834b758");
extern const char msg_decodeFailed[] __asm__("s_0834b794");
extern const char msg_escMutexWait[] __asm__("s_0834b7d4");
extern const char msg_escMutexSignal[] __asm__("s_0834b814");
extern const char msg_writeFailed[] __asm__("s_0834b858");
extern const char msg_writeShort[] __asm__("s_0834b890");
extern const char msg_mutexSignal[] __asm__("s_0834b8cc");
extern const char str_error[] __asm__("s_083484ec");
extern const char msg_sendFailed[] __asm__("s_0834b90c");

int sNetAccess_WriteCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_08150bb0");

static inline unsigned int sNetAccess_CheckESCSequence(struct NetAccess *n, const char *data, unsigned int *len)
{
    const char *p = data;
    int cont = 1;
    int found = 0;
    unsigned int pending = 0;
    unsigned int i;
    unsigned int now;

    if (n != 0) {
        pending = n->escCount;
        if (p[0] != '+')
            found = 1;
        else if (now = StarRec_PAL_GetTickCount() - n->lastTick, (n->escCount == 0) & (now <= 749))
            found = 1;
        else if (StarRec_PAL_MutexWait(n->escMutex) != 0)
            CDispatcher_SendError2Router(n->owner, msg_escMutexWait);
        else {
            i = 0;
            do {
                if (p[i] == '+') {
                    n->escTicks[n->escCount] = StarRec_PAL_GetTickCount();
                    if (++n->escCount > 3)
                        found = 1;
                } else
                    found = 1;
                i++;
                if (i >= *len || found)
                    cont = 0;
            } while (cont == 1);
            if (StarRec_PAL_MutexSignal(n->escMutex) != 0)
                CDispatcher_SendError2Router(n->owner, msg_escMutexSignal);
        }
        if (found == 1) {
            if (StarRec_PAL_MutexWait(n->escMutex) != 0)
                CDispatcher_SendError2Router(n->owner, msg_escMutexWait);
            else {
                StarRec_PAL_memset(&n->lastTick, 0, 20);
                n->lastTick = StarRec_PAL_GetTickCount();
                if (StarRec_PAL_MutexSignal(n->escMutex) != 0)
                    CDispatcher_SendError2Router(n->owner, msg_escMutexSignal);
            }
        } else {
            pending = 0;
            *len = 0;
        }
    }
    return pending;
}

int sNetAccess_WriteCallback(void *h, struct NetAccess_Call *call)
{
    char esc[3];
    int err;
    const char *result;
    char *buf2;
    char *buf;
    void *resp;
    const char *data;
    const char *codec;
    int *handle;
    unsigned int decLen;
    int written;
    unsigned int pending;
    struct NetAccess *n;

    err = 0;
    resp = 0;
    data = 0;
    codec = 0;
    handle = 0;
    buf = 0;
    result = str_writeErrorNone;
    decLen = 0;
    written = 0;
    memcpy(esc, esc_seq, 3);
    if (h == 0)
        err = 1;
    else {
        n = h;
        if (call == 0) {
            CDispatcher_SendError2Router(n->owner, msg_invalidMsg);
            err = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(n->owner, msg_badType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_respFailed);
                err = 1;
            } else if (StarRec_PAL_MutexWait(n->ioMutex) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                err = 1;
            } else {
                if (n->power != 4) {
                    CDispatcher_SendInfo2Router(n->owner, msg_powerOff);
                    result = str_writeErrorPhoneOff;
                } else if (n->status == 5) {
                    CDispatcher_SendError2Router(n->owner, msg_update);
                    result = str_writeErrorPhoneOff;
                } else if (GCFStruct_GetInteger(call, str_handle, &handle) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_getInteger);
                    result = str_resultParamError;
                } else if (n->port[*handle].id == 0) {
                    CDispatcher_SendError2Router(n->owner, msg_portNotOpen);
                    result = str_writeErrorNotOpen;
                } else if (n->port[*handle].open == 0) {
                    CDispatcher_SendError2Router(n->owner, msg_portNotConnected);
                    result = str_writeErrorNotOpen;
                } else if (GCFStruct_GetString(call, str_data, &data) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_getData);
                    result = str_resultParamError;
                } else if (GCFStruct_GetIdentifier(call, str_codec, &codec) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_getCodec);
                    result = str_writeErrorDefault;
                } else if (StarRec_StrCodecMgrDecode(n->codecMgr, codec, data, StarRec_PAL_strlen(data), 0, &decLen) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_decodeFailed);
                    err = 1;
                } else if ((buf = internStarRec_PAL_calloc(decLen + 1, 1)) == 0) {
                    CDispatcher_SendError2Router(n->owner, msg_callocFailed);
                    err = 1;
                } else if ((buf2 = internStarRec_PAL_calloc(decLen + 0x80, 1)) == 0) {
                    CDispatcher_SendError2Router(n->owner, msg_callocFailed);
                    err = 1;
                } else if (StarRec_StrCodecMgrDecode(n->codecMgr, codec, data, StarRec_PAL_strlen(data), buf, &decLen) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_decodeFailed);
                    err = 1;
                } else {
                    if (n->status == 3) {
                        if (n->escEnabled != 0) {
                            if (n->escPort == *handle) {
                                pending = sNetAccess_CheckESCSequence(n, buf, &decLen);
                                __asm__ volatile ("" : : "r" (pending));
                                if (pending != 0)
                                    sNetAccess_XmitSermuxPort(n, *handle, esc, pending);
                                if (decLen != 0)
                                    sNetAccess_XmitSermuxPort(n, *handle, buf, decLen);
                            } else
                                sNetAccess_XmitSermuxPort(n, *handle, buf, decLen);
                        } else if (writeNetAccessIO(n->io, buf, decLen, &written) != 0)
                            CDispatcher_SendError2Router(n->owner, msg_writeFailed);
                        else if (decLen != written)
                            CDispatcher_SendError2Router(n->owner, msg_writeShort);
                    }
                    internStarRec_PAL_free(buf2);
                    internStarRec_PAL_free(buf);
                    buf = 0;
                }
                if (StarRec_PAL_MutexSignal(n->ioMutex) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                    err = 1;
                }
            }
            if (err == 0) {
                if (sNetAccess_SendGCFResp(n, resp, str_error, result) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                    internStarRec_PAL_free(resp);
                    resp = 0;
                    err = 1;
                }
            } else {
                if (resp != 0) {
                    internStarRec_PAL_free(resp);
                    resp = 0;
                }
                if (buf != 0)
                    internStarRec_PAL_free(buf);
            }
        }
    }
    return err;
}
