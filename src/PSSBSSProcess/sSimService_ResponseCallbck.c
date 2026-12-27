/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfAddr {
    char *name;
};

struct GcfMsg {
    int type;
    int pad4;
    int pad8;
    struct GcfAddr *src;
};

struct sSimService {
    void *owner;
    char pad04[0x10 - 0x04];
    void *sema;
    char pad14[0x24 - 0x14];
    int nadHandle;
    int sapHandle;
    char *nadReadName;
    char *nadWriteName;
    char *sapReadName;
    char *sapWriteName;
    char *startName;
    char *stopName;
    char *regName;
    char *deregName;
    char *readBuf;
    int readSize;
    int readPos;
    void *mutex;
    int readPending;
    char pad60[0x68 - 0x60];
    unsigned int state;
    char pad6c[0x74 - 0x6c];
    void *connectResp;
    char pad78[0x80 - 0x78];
    void *codecMgr;
    const char *codec;
    char pad88[0x8c - 0x88];
    char client[0x6f8 - 0x8c];
    unsigned int clientState;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, char **value) __asm__("FUN_08048620");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out, unsigned int *outLen) __asm__("FUN_08047a34");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int SIMClient_disconnect(void *client, int mode) __asm__("FUN_0815ea50");
int SIMClient_write(void *client, void *data, int len, int *written) __asm__("FUN_0815eae8");
int SIMClient_continue(void *client, int mode, char *state) __asm__("FUN_0815eb34");
int SIMClient_handover(void *client) __asm__("FUN_0815eb72");
int sSimService_SendReadCall(struct sSimService *s, int handle, const char *dst) __asm__("FUN_08156350");
int sSimService_SendGCFResp(struct sSimService *s, void *resp, const char *name, const char *value) __asm__("FUN_08154c9c");

extern const char str_resultOk[] __asm__("s_0834db38");
extern const char id_result[] __asm__("s_0834dc90");
extern const char id_data[] __asm__("s_0834f8e4");
extern const char id_error[] __asm__("s_0834fed4");
extern const char id_simapResult[] __asm__("s_083506dc");
extern const char str_writeErrorNone[] __asm__("s_0834ff24");
extern const char str_readErrorNone[] __asm__("s_08350078");
extern const char str_readErrorPhoneOff[] __asm__("s_08350488");
extern const char str_separator[] __asm__("d_083507b0");
extern const char msg_invalidMsg[] __asm__("s_0834fe6c");
extern const char msg_invalidType[] __asm__("s_0834fe9c");
extern const char msg_wsGetError[] __asm__("s_0834fedc");
extern const char msg_wsHandover[] __asm__("s_0834ff38");
extern const char msg_wsContinue[] __asm__("s_0834ff70");
extern const char msg_wsSemaSignal[] __asm__("s_0834ffac");
extern const char msg_rsGetData[] __asm__("s_0834ffec");
extern const char msg_rsGetError[] __asm__("s_08350030");
extern const char msg_rsSendRead[] __asm__("s_08350088");
extern const char msg_rsDisconnect[] __asm__("s_083500cc");
extern const char msg_rsDisconnected[] __asm__("s_0835010c");
extern const char msg_rsCalloc[] __asm__("s_08350158");
extern const char msg_rsDecode[] __asm__("s_08350194");
extern const char msg_rsWrite[] __asm__("s_083501d8");
extern const char msg_rsWriteFailed[] __asm__("s_08350214");
extern const char msg_rsWriteShort[] __asm__("s_0835025c");
extern const char msg_wcGetError[] __asm__("s_083502ac");
extern const char msg_wcDisconnected[] __asm__("s_083502f4");
extern const char msg_wcHandover[] __asm__("s_08350348");
extern const char msg_wcSendRead[] __asm__("s_08350380");
extern const char msg_rcGetData[] __asm__("s_083503c4");
extern const char msg_rcGetError[] __asm__("s_08350408");
extern const char msg_rcDisconnected[] __asm__("s_08350450");
extern const char msg_rcPhoneOff[] __asm__("s_083504a0");
extern const char msg_rcSendResp[] __asm__("s_083504d0");
extern const char msg_rcAllowRead[] __asm__("s_08350514");
extern const char msg_rcMutexWait[] __asm__("s_08350554");
extern const char msg_rcCalloc[] __asm__("s_08350594");
extern const char msg_rcDecode[] __asm__("s_083505d0");
extern const char msg_rcMutexSignal[] __asm__("s_08350614");
extern const char msg_rcSemaSignal[] __asm__("s_08350658");
extern const char msg_startGetResult[] __asm__("s_08350698");
extern const char msg_startGetSimap[] __asm__("s_083506ec");
extern const char msg_startCalloc[] __asm__("s_08350738");
extern const char msg_startStrcpy[] __asm__("s_08350774");
extern const char msg_startStrcat[] __asm__("s_083507b4");
extern const char msg_startSetResponse[] __asm__("s_083507f0");
extern const char msg_stopGetData[] __asm__("s_08350830");
extern const char msg_stopCalloc[] __asm__("s_0834fcc4");
extern const char msg_stopStrcpy[] __asm__("s_0834fd00");
extern const char msg_stopStrcat[] __asm__("s_08350874");
extern const char msg_stopSetResponse[] __asm__("s_083508b0");

static __inline__ int sSimService_HnWrSIMSrvrResp(struct sSimService *s, struct GcfMsg *msg)
{
    int err = 0;
    char *error = 0;

    if (GCFStruct_GetIdentifier(msg, id_error, &error) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_wsGetError);
        err = 1;
    } else if (StarRec_PAL_strcmp(error, str_writeErrorNone) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_wsHandover);
        err = 1;
    } else if (s->state == 2 || s->state == 3 || s->state == 4) {
        if (SIMClient_handover(s->client) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_wsContinue);
            err = 1;
        } else if (StarRec_PAL_SemaSignal(s->sema) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_wsSemaSignal);
            err = 1;
        }
    }
    return err;
}

static __inline__ int sSimService_HnRdSIMSrvrResp(struct sSimService *s, struct GcfMsg *msg)
{
    int err = 0;
    char *error = 0;
    char *data = 0;
    unsigned int outLen = 0;
    int written = 0;
    char *buf;

    if (GCFStruct_GetString(msg, id_data, &data) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rsGetData);
        err = 1;
    } else if (GCFStruct_GetIdentifier(msg, id_error, &error) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rsGetError);
        err = 1;
    } else if (StarRec_PAL_strcmp(error, str_readErrorNone) != 0) {
        if (s->state == 2 || s->state == 3 || s->state == 4) {
            if (StarRec_PAL_strlen(data) != 0) {
                if (sSimService_SendReadCall(s, s->sapHandle, s->sapReadName) != 0) {
                    CDispatcher_SendError2Router(s->owner, msg_rsSendRead);
                    err = 1;
                }
            } else if (s->clientState != 3) {
                if (SIMClient_disconnect(s->client, 1) != 0) {
                    CDispatcher_SendError2Router(s->owner, msg_rsDisconnect);
                    err = 1;
                } else
                    s->clientState = 3;
            }
        }
    } else if (s->clientState != 1 && s->clientState != 2 && s->clientState != 3)
        CDispatcher_SendInfo2Router(s->owner, msg_rsDisconnected);
    else if (StarRec_PAL_strlen(data) != 0) {
        if (StarRec_StrCodecMgrDecode(s->codecMgr, s->codec, data, StarRec_PAL_strlen(data), 0, &outLen) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_rsDecode);
            err = 1;
        } else if ((buf = internStarRec_PAL_calloc(outLen, 1)) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_rsCalloc);
            err = 1;
        } else if (StarRec_StrCodecMgrDecode(s->codecMgr, s->codec, data, StarRec_PAL_strlen(data), buf, &outLen) != 0) {
            internStarRec_PAL_free(buf);
            CDispatcher_SendError2Router(s->owner, msg_rsDecode);
            err = 1;
        } else {
            if (SIMClient_write(s->client, buf, outLen, &written) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_rsWrite);
                err = 1;
            } else if (written < 0)
                CDispatcher_SendError2Router(s->owner, msg_rsWriteFailed);
            else if (outLen > (unsigned int)written)
                CDispatcher_SendError2Router(s->owner, msg_rsWriteShort);
            internStarRec_PAL_free(buf);
        }
    } else if (s->state == 2 || s->state == 3 || s->state == 4) {
        if (sSimService_SendReadCall(s, s->sapHandle, s->sapReadName) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_rsSendRead);
            err = 1;
        }
    }
    return err;
}

static __inline__ int sSimService_HnWrSIMClntResp(struct sSimService *s, struct GcfMsg *msg)
{
    int err = 0;
    char *error = 0;

    if (GCFStruct_GetIdentifier(msg, id_error, &error) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_wcGetError);
        err = 1;
    } else if (StarRec_PAL_strcmp(error, str_writeErrorNone) != 0) {
        if (s->clientState != 2 && s->clientState != 3)
            CDispatcher_SendInfo2Router(s->owner, msg_wcDisconnected);
        else {
            CDispatcher_SendError2Router(s->owner, msg_wcHandover);
            err = 1;
        }
    } else if (s->state == 2 || s->state == 3 || s->state == 4) {
        if (sSimService_SendReadCall(s, s->sapHandle, s->sapReadName) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_wcSendRead);
            err = 1;
        }
    }
    return err;
}

static __inline__ int sSimService_HnRdSIMClntResp(struct sSimService *s, struct GcfMsg *msg)
{
    int err = 0;
    char *error = 0;
    char *data = 0;
    unsigned int outLen = 0;

    if (GCFStruct_GetString(msg, id_data, &data) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rcGetData);
        err = 1;
    } else if (GCFStruct_GetIdentifier(msg, id_error, &error) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rcGetError);
        err = 1;
    } else if (StarRec_PAL_strcmp(error, str_readErrorNone) != 0) {
        if (s->clientState != 2 && s->clientState != 3)
            CDispatcher_SendInfo2Router(s->owner, msg_rcDisconnected);
        else if (StarRec_PAL_strcmp(error, str_readErrorPhoneOff) == 0) {
            CDispatcher_SendInfo2Router(s->owner, msg_rcPhoneOff);
            if (s->state == 2 || s->state == 3 || s->state == 4) {
                s->state = 1;
                if (s->connectResp != 0) {
                    if (sSimService_SendGCFResp(s, s->connectResp, id_result, str_resultOk) != 0) {
                        CDispatcher_SendError2Router(s->owner, msg_rcSendResp);
                        GCFStruct_FreeGCFStruct(s->connectResp);
                    }
                    s->connectResp = 0;
                }
            }
        } else {
            CDispatcher_SendInfo2Router(s->owner, msg_rcAllowRead);
            s->readPending = 0;
        }
    } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rcMutexWait);
        err = 1;
    } else {
        if (StarRec_StrCodecMgrDecode(s->codecMgr, s->codec, data, StarRec_PAL_strlen(data), 0, &outLen) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_rcDecode);
            err = 1;
        } else if ((s->readBuf = internStarRec_PAL_calloc(outLen, 1)) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_rcCalloc);
            err = 1;
        } else if (StarRec_StrCodecMgrDecode(s->codecMgr, s->codec, data, StarRec_PAL_strlen(data), s->readBuf, &outLen) != 0) {
            internStarRec_PAL_free(s->readBuf);
            s->readBuf = 0;
            CDispatcher_SendError2Router(s->owner, msg_rcDecode);
            err = 1;
        } else
            s->readSize = outLen;
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_rcMutexSignal);
            err = 1;
        }
        if (s->state == 2 || s->state == 3 || s->state == 4) {
            if (StarRec_PAL_SemaSignal(s->sema) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_rcSemaSignal);
                err = 1;
            }
        }
    }
    return err;
}

static __inline__ int sSimService_HnStrtSimAPResp(struct sSimService *s, struct GcfMsg *msg)
{
    int err = 0;
    char *result = 0;
    char *simapResult = 0;
    char *buf;
    unsigned int len;

    if (GCFStruct_GetIdentifier(msg, id_result, &result) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_startGetResult);
        err = 1;
    } else if (GCFStruct_GetIdentifier(msg, id_simapResult, &simapResult) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_startGetSimap);
        err = 1;
    } else {
        len = StarRec_PAL_strlen(result) + 1;
        len += StarRec_PAL_strlen(simapResult);
        buf = internStarRec_PAL_calloc(len + 1, 1);
        if (buf == 0) {
            CDispatcher_SendError2Router(s->owner, msg_startCalloc);
            err = 1;
        } else {
            if (StarRec_PAL_strcpy(buf, result) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_startStrcpy);
                err = 1;
            } else if (StarRec_PAL_strcat(buf, str_separator) == 0 || StarRec_PAL_strcat(buf, simapResult) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_startStrcat);
                err = 1;
            } else if (SIMClient_continue(s->client, 0, buf) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_startSetResponse);
                err = 1;
            }
            internStarRec_PAL_free(buf);
        }
    }
    return err;
}

static __inline__ int sSimService_HnStopSimAPResp(struct sSimService *s, struct GcfMsg *msg)
{
    int err = 0;
    char *result = 0;
    char *simapResult = 0;
    char *buf;
    unsigned int len;

    if (GCFStruct_GetIdentifier(msg, id_result, &result) != 0 || GCFStruct_GetIdentifier(msg, id_simapResult, &simapResult) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_stopGetData);
        err = 1;
    } else {
        len = StarRec_PAL_strlen(result) + 1;
        len += StarRec_PAL_strlen(simapResult);
        buf = internStarRec_PAL_calloc(len + 1, 1);
        if (buf == 0) {
            CDispatcher_SendError2Router(s->owner, msg_stopCalloc);
            err = 1;
        } else {
            if (StarRec_PAL_strcpy(buf, result) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_stopStrcpy);
                err = 1;
            } else if (StarRec_PAL_strcat(buf, str_separator) == 0 || StarRec_PAL_strcat(buf, simapResult) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_stopStrcat);
                err = 1;
            } else if (SIMClient_continue(s->client, 1, buf) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_stopSetResponse);
                err = 1;
            }
            internStarRec_PAL_free(buf);
        }
    }
    return err;
}

int sSimService_ResponseCallbck(void *handle, struct GcfMsg *msg) __asm__("FUN_08156f60");

int sSimService_ResponseCallbck(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sSimService *s;

    if (handle == 0)
        err = 1;
    else {
        s = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(s->owner, msg_invalidMsg);
            err = 1;
        } else if (msg->type != 2) {
            CDispatcher_SendError2Router(s->owner, msg_invalidType);
            err = 1;
        } else if (s->sapWriteName != 0 && StarRec_PAL_strcmp(s->sapWriteName, msg->src->name) == 0)
            err = sSimService_HnWrSIMSrvrResp(s, msg);
        else if (s->sapReadName != 0 && StarRec_PAL_strcmp(s->sapReadName, msg->src->name) == 0)
            err = sSimService_HnRdSIMSrvrResp(s, msg);
        else if (s->nadWriteName != 0 && StarRec_PAL_strcmp(s->nadWriteName, msg->src->name) == 0)
            err = sSimService_HnWrSIMClntResp(s, msg);
        else if (s->nadReadName != 0 && StarRec_PAL_strcmp(s->nadReadName, msg->src->name) == 0)
            err = sSimService_HnRdSIMClntResp(s, msg);
        else if (s->startName != 0 && StarRec_PAL_strcmp(s->startName, msg->src->name) == 0)
            err = sSimService_HnStrtSimAPResp(s, msg);
        else if (s->stopName != 0 && StarRec_PAL_strcmp(s->stopName, msg->src->name) == 0)
            err = sSimService_HnStopSimAPResp(s, msg);
        else if (s->regName != 0 && StarRec_PAL_strcmp(s->regName, msg->src->name) == 0)
            ;
        else if (s->deregName != 0 && StarRec_PAL_strcmp(s->deregName, msg->src->name) == 0)
            ;
    }
    return err;
}
