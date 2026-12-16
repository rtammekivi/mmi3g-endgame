/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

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
    char pad04[0x20];
    int f24;
    int f28;
    char *f2c;
    char *f30;
    char *f34;
    char *f38;
    char *f3c;
    char *f40;
    char *f44;
    char *dstAddr;
    char pad4c[0x10];
    int f5c;
    char pad60[0x08];
    int state;
    int f6c;
    char pad70[0x0c];
    char *evDest;
    char pad80[0x08];
    char *srcAddr;
    char client[0x66c];
    int simState;
    int f6fc;
    void *eventMgr;
};

struct SimIo {
    struct sSimService *s;
    int dlci;
    int (*write)(struct sSimService *s, const char *data, int len);
    int (*read)(struct sSimService *s, char *buf, int len);
    int (*exec)(struct sSimService *s, int cmd, const char *param);
};

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int SIMClient_init(void *client) __asm__("FUN_0815e7e4");
int SIMClient_open(void *client, int type, void *f0c, void *arg, void *f10) __asm__("FUN_0815e85c");
int SIMClient_deInit(void *client) __asm__("FUN_0815e822");
int sSimService_SendGCFResp(struct sSimService *s, void *resp, const char *name, const char *value) __asm__("FUN_08154c9c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int sSimService_GetNextCallId(struct sSimService *s, int *id) __asm__("FUN_08154e58");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int sSimService_SIMClientWrite(struct sSimService *s, const char *data, int len) __asm__("FUN_08156c8c");
int sSimService_SIMClientRead(struct sSimService *s, char *buf, int len) __asm__("FUN_08156608");
int sSimService_SIMClientExec(struct sSimService *s, int cmd, const char *param) __asm__("FUN_08154eb0");
void sSimService_ClientCallback(void *ev, struct sSimService *s) __asm__("FUN_08156858");

extern const char str_resultOk[] __asm__("s_0834db38");
extern const char msg_invalidMsg[] __asm__("s_0834e7cc");
extern const char msg_invalidType[] __asm__("s_0834e7fc");
extern const char msg_createFailed[] __asm__("s_0834e834");
extern const char id_sapHandle[] __asm__("s_0834e878");
extern const char msg_sapHandleFailed[] __asm__("s_0834e884");
extern const char id_sapReadName[] __asm__("s_0834e8cc");
extern const char msg_sapReadNameFailed[] __asm__("s_0834e8dc");
extern const char id_sapWriteName[] __asm__("s_0834e928");
extern const char msg_sapWriteNameFailed[] __asm__("s_0834e938");
extern const char id_nadHandle[] __asm__("s_0834e984");
extern const char msg_nadHandleFailed[] __asm__("s_0834e990");
extern const char id_dlci[] __asm__("s_0834e9d8");
extern const char msg_dlciFailed[] __asm__("s_0834e9e0");
extern const char id_nadPhoneName[] __asm__("s_0834ea24");
extern const char msg_nadPhoneNameFailed[] __asm__("s_0834ea34");
extern const char id_nadReadName[] __asm__("s_0834ea80");
extern const char msg_nadReadNameFailed[] __asm__("s_0834ea90");
extern const char id_nadWriteName[] __asm__("s_0834eadc");
extern const char msg_nadWriteNameFailed[] __asm__("s_0834eaec");
extern const char msg_alreadyOpen[] __asm__("s_0834eb38");
extern const char str_resultNotAllowed[] __asm__("s_0834eb74");
extern const char msg_callocFailed[] __asm__("s_0834ebd0");
extern const char suf_start[] __asm__("s_0834eb94");
extern const char suf_stop[] __asm__("s_0834eba0");
extern const char suf_reg[] __asm__("s_0834ebac");
extern const char suf_dereg[] __asm__("s_0834ebbc");
extern const char msg_strcpyFailed[] __asm__("s_0834ec0c");
extern const char msg_initFailed[] __asm__("s_0834ec48");
extern const char msg_openFailed[] __asm__("s_0834ec80");
extern const char str_version[] __asm__("s_0834ecb8");
extern const char id_result[] __asm__("s_0834dc90");
extern const char msg_sendRespFailed[] __asm__("s_0834ece0");
extern const char str_evDiscRemote[] __asm__("s_0834e728");
extern const char str_evError[] __asm__("s_0834d28c");
extern const char msg_regFailed[] __asm__("s_0834ed24");
extern const char msg_gcfStrcpyFailed[] __asm__("s_0834ed64");
extern const char msg_rcInitFailed[] __asm__("s_0834ed98");
extern const char msg_rcAddAddrFailed[] __asm__("s_0834edd0");
extern const char msg_rcCallIdFailed[] __asm__("s_0834ee10");
extern const char id_eventList[] __asm__("s_0834df6c");
extern const char msg_rcInitListFailed[] __asm__("s_0834ee54");
extern const char str_evSimState[] __asm__("s_0834e5f4");
extern const char msg_rcAppendListFailed[] __asm__("s_0834ee94");
extern const char msg_rcAppendFailed[] __asm__("s_0834eedc");
extern const char msg_rcSendFailed[] __asm__("s_0834ef18");
extern const char msg_sendRegCallFailed[] __asm__("s_0834ef64");
extern const char str_resultParamError[] __asm__("s_0834dddc");

static __inline__ int sSimService_SendRegisterEventsCall(struct sSimService *s)
{
    int err = 0;
    struct GCFStruct *gcf = 0;
    void *list = 0;

    if (GCFStruct_Init(&gcf) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rcInitFailed);
        err = 1;
    } else if (GCFStruct_AddGCFAddr(&gcf->dst, s->f44) != 0
               || GCFStruct_AddGCFAddr(&gcf->src, s->srcAddr) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rcAddAddrFailed);
        err = 1;
    } else if (sSimService_GetNextCallId(s, &gcf->seq) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rcCallIdFailed);
        err = 1;
    } else {
        gcf->type = 1;
        if (GCFStruct_InitListFV(&list, id_eventList) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_rcInitListFailed);
            err = 1;
        } else if (GCFStruct_AppendStringListFV(list, str_evSimState) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_rcAppendListFailed);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, list) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_rcAppendFailed);
            err = 1;
        } else if (CDispatcher_SendGCFStruct2Router(s->owner, gcf) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_rcSendFailed);
            err = 1;
        }
    }
    if (err != 0 && gcf != 0)
        GCFStruct_FreeGCFStruct(gcf);
    return err;
}

int sSimService_OpenCallback(struct sSimService *handle, struct GcfMsg *msg) __asm__("FUN_08155aac");

int sSimService_OpenCallback(struct sSimService *handle, struct GcfMsg *msg)
{
    struct sSimService *s;
    int ok = 0;
    const char *result = str_resultOk;
    char *sapRead = 0;
    char *sapWrite = 0;
    char *nadPhone = 0;
    char *nadRead = 0;
    char *nadWrite = 0;
    void *resp = 0;
    int *dlci = 0;
    int *nadHandle = 0;
    int *sapHandle = 0;
    struct SimIo io;

    if (handle == 0)
        ok = 1;
    else if (s = handle, msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_invalidMsg);
        ok = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(s->owner, msg_invalidType);
        ok = 1;
    } else {
        if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_createFailed);
            ok = 1;
        } else if (GCFStruct_GetInteger(msg, id_sapHandle, &sapHandle) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_sapHandleFailed);
            result = str_resultParamError;
        } else if (GCFStruct_GetString(msg, id_sapReadName, &sapRead) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_sapReadNameFailed);
            result = str_resultParamError;
        } else if (GCFStruct_GetString(msg, id_sapWriteName, &sapWrite) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_sapWriteNameFailed);
            result = str_resultParamError;
        } else if (GCFStruct_GetInteger(msg, id_nadHandle, &nadHandle) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_nadHandleFailed);
            result = str_resultParamError;
        } else if (GCFStruct_GetInteger(msg, id_dlci, &dlci) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_dlciFailed);
            result = str_resultParamError;
        } else if (GCFStruct_GetString(msg, id_nadPhoneName, &nadPhone) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_nadPhoneNameFailed);
            result = str_resultParamError;
        } else if (GCFStruct_GetString(msg, id_nadReadName, &nadRead) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_nadReadNameFailed);
            result = str_resultParamError;
        } else if (GCFStruct_GetString(msg, id_nadWriteName, &nadWrite) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_nadWriteNameFailed);
            result = str_resultParamError;
        } else if (s->state != 0) {
            CDispatcher_SendError2Router(s->owner, msg_alreadyOpen);
            result = str_resultNotAllowed;
        } else {
            if ((s->f38 = internStarRec_PAL_calloc(StarRec_PAL_strlen(sapWrite) + 1, 1)) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                ok = 1;
            } else if ((s->f34 = internStarRec_PAL_calloc(StarRec_PAL_strlen(sapRead) + 1, 1)) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                ok = 1;
            } else if ((s->f30 = internStarRec_PAL_calloc(StarRec_PAL_strlen(nadWrite) + 1, 1)) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                ok = 1;
            } else if ((s->f2c = internStarRec_PAL_calloc(StarRec_PAL_strlen(nadRead) + 1, 1)) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                ok = 1;
            } else if ((s->f3c = internStarRec_PAL_calloc(StarRec_PAL_strlen(nadPhone) + StarRec_PAL_strlen(suf_start) + 1, 1)) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                ok = 1;
            } else if ((s->f40 = internStarRec_PAL_calloc(StarRec_PAL_strlen(nadPhone) + StarRec_PAL_strlen(suf_stop) + 1, 1)) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                ok = 1;
            } else if ((s->f44 = internStarRec_PAL_calloc(StarRec_PAL_strlen(nadPhone) + StarRec_PAL_strlen(suf_reg) + 1, 1)) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                ok = 1;
            } else if ((s->dstAddr = internStarRec_PAL_calloc(StarRec_PAL_strlen(nadPhone) + StarRec_PAL_strlen(suf_dereg) + 1, 1)) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                ok = 1;
            } else if (StarRec_PAL_strcpy(s->f38, sapWrite) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcpy(s->f34, sapRead) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcpy(s->f30, nadWrite) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcpy(s->f2c, nadRead) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcpy(s->f3c, nadPhone) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcat(s->f3c, suf_start) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcpy(s->f40, nadPhone) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcat(s->f40, suf_stop) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcpy(s->f44, nadPhone) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcat(s->f44, suf_reg) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcpy(s->dstAddr, nadPhone) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else if (StarRec_PAL_strcat(s->dstAddr, suf_dereg) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                ok = 1;
            } else {
                s->f6c = 0;
                s->f24 = *nadHandle;
                s->f28 = *sapHandle;
                io.s = s;
                io.dlci = *dlci;
                io.read = sSimService_SIMClientRead;
                io.write = sSimService_SIMClientWrite;
                io.exec = sSimService_SIMClientExec;
                if (SIMClient_init(s->client) != 0) {
                    CDispatcher_SendError2Router(s->owner, msg_initFailed);
                    ok = 1;
                } else if (SIMClient_open(s->client, 0, sSimService_ClientCallback, &io, s) != 0) {
                    SIMClient_deInit(s->client);
                    CDispatcher_SendError2Router(s->owner, msg_openFailed);
                    ok = 1;
                } else
                    s->state = 1;
            }
        }
        if (ok == 0) {
            CDispatcher_SendInfo2Router(s->owner, str_version);
            if (sSimService_SendGCFResp(s, resp, id_result, result) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_sendRespFailed);
                GCFStruct_FreeGCFStruct(resp);
                ok = 1;
            }
            if (s->evDest == 0) {
                char *name = msg->src->name;
                if (EventMgr_RegisterEvent(s->eventMgr, str_evDiscRemote, name) != 0
                    || EventMgr_RegisterEvent(s->eventMgr, str_evError, name) != 0) {
                    CDispatcher_SendError2Router(s->owner, msg_regFailed);
                    ok = 1;
                } else {
                    s->evDest = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
                    if (s->evDest == 0) {
                        CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                        ok = 1;
                    } else if (StarRec_PAL_strcpy(s->evDest, name) == 0) {
                        CDispatcher_SendError2Router(s->owner, msg_gcfStrcpyFailed);
                        ok = 1;
                    }
                }
            }
            if (sSimService_SendRegisterEventsCall(s) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_sendRegCallFailed);
                ok = 1;
            }
        } else {
            if (s->f38 != 0) {
                internStarRec_PAL_free(s->f38);
                s->f38 = 0;
            }
            if (s->f34 != 0) {
                internStarRec_PAL_free(s->f34);
                s->f34 = 0;
            }
            if (s->f30 != 0) {
                internStarRec_PAL_free(s->f30);
                s->f30 = 0;
            }
            if (s->f2c != 0) {
                internStarRec_PAL_free(s->f2c);
                s->f2c = 0;
            }
            if (s->f3c != 0) {
                internStarRec_PAL_free(s->f3c);
                s->f3c = 0;
            }
            if (s->f40 != 0) {
                internStarRec_PAL_free(s->f40);
                s->f40 = 0;
            }
            if (s->f44 != 0) {
                internStarRec_PAL_free(s->f44);
                s->f44 = 0;
            }
            if (s->dstAddr != 0) {
                internStarRec_PAL_free(s->dstAddr);
                s->dstAddr = 0;
            }
            if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return ok;
}
