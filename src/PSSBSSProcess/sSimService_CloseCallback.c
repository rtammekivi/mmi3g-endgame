/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct GcfMsg {
    int type;
};

struct sSimService {
    void *owner;
    char pad04[0x20];
    int f24;
    int f28;
    void *f2c;
    void *f30;
    void *f34;
    void *f38;
    void *f3c;
    void *f40;
    void *f44;
    const char *dstAddr;
    char pad4c[0x10];
    int f5c;
    char pad60[0x08];
    int state;
    char pad6c[0x10];
    char *evDest;
    char pad80[0x08];
    const char *srcAddr;
    char client[0x66c];
    int simState;
    int f6fc;
    void *eventMgr;
};

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int SIMClient_close(void *client) __asm__("FUN_0815e984");
int SIMClient_deInit(void *client) __asm__("FUN_0815e822");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int sSimService_GetNextCallId(struct sSimService *s, int *id) __asm__("FUN_08154e58");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sSimService_SendGCFResp(struct sSimService *s, void *resp, const char *name, const char *value) __asm__("FUN_08154c9c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char str_resultOk[] __asm__("s_0834db38");
extern const char msg_invalidMsg[] __asm__("s_0834e39c");
extern const char msg_invalidType[] __asm__("s_0834e3cc");
extern const char msg_createFailed[] __asm__("s_0834e404");
extern const char msg_notOpened[] __asm__("s_0834e448");
extern const char str_resultNotOpen[] __asm__("s_0834dc34");
extern const char msg_closeFailed[] __asm__("s_0834e480");
extern const char msg_deInitFailed[] __asm__("s_0834e4bc");
extern const char msg_initFailed[] __asm__("s_0834e4f8");
extern const char msg_addAddrFailed[] __asm__("s_0834e530");
extern const char msg_callIdFailed[] __asm__("s_0834e570");
extern const char id_eventList[] __asm__("s_0834df6c");
extern const char msg_initListFailed[] __asm__("s_0834e5b4");
extern const char str_evSimState[] __asm__("s_0834e5f4");
extern const char msg_appendListFailed[] __asm__("s_0834e608");
extern const char msg_appendFailed[] __asm__("s_0834e650");
extern const char msg_sendFailed[] __asm__("s_0834e68c");
extern const char msg_sendDeRegFailed[] __asm__("s_0834e6d8");
extern const char str_evDiscRemote[] __asm__("s_0834e728");
extern const char str_evError[] __asm__("s_0834d28c");
extern const char msg_deRegFailed[] __asm__("s_0834e744");
extern const char id_result[] __asm__("s_0834dc90");
extern const char msg_sendRespFailed[] __asm__("s_0834e788");

static __inline__ int sSimService_SendDeRegisterEventsCall(struct sSimService *s, int type)
{
    struct GCFStruct *gcf = 0;
    void *list = 0;
    int err = 0;

    if (GCFStruct_Init(&gcf) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_initFailed);
        err = 1;
    } else if (GCFStruct_AddGCFAddr(&gcf->dst, s->dstAddr) != 0
               || GCFStruct_AddGCFAddr(&gcf->src, s->srcAddr) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_addAddrFailed);
        err = 1;
    } else if (sSimService_GetNextCallId(s, &gcf->seq) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_callIdFailed);
        err = 1;
    } else {
        gcf->type = type;
        if (GCFStruct_InitListFV(&list, id_eventList) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_initListFailed);
            err = 1;
        } else if (GCFStruct_AppendStringListFV(list, str_evSimState) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_appendListFailed);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, list) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_appendFailed);
            err = 1;
        } else if (CDispatcher_SendGCFStruct2Router(s->owner, gcf) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_sendFailed);
            err = 1;
        }
    }
    if (err != 0 && gcf != 0)
        GCFStruct_FreeGCFStruct(gcf);
    return err;
}

int sSimService_CloseCallback(struct sSimService *handle, struct GcfMsg *msg) __asm__("FUN_081557e4");

int sSimService_CloseCallback(struct sSimService *handle, struct GcfMsg *msg)
{
    struct sSimService *s;
    int ok = 0;
    void *resp = 0;
    const char *result = str_resultOk;
    int type;

    if (handle == 0)
        ok = 1;
    else if (s = handle, msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_invalidMsg);
        ok = 1;
    } else if ((type = msg->type) != 1) {
        CDispatcher_SendError2Router(s->owner, msg_invalidType);
        ok = 1;
    } else {
        if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            ok = 1;
            CDispatcher_SendError2Router(s->owner, msg_createFailed);
        } else if (s->state == 0) {
            CDispatcher_SendError2Router(s->owner, msg_notOpened);
            result = str_resultNotOpen;
        } else {
            if (SIMClient_close(s->client) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_closeFailed);
                ok = 1;
            } else if (SIMClient_deInit(s->client) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_deInitFailed);
                ok = 1;
            } else if (sSimService_SendDeRegisterEventsCall(s, type) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_sendDeRegFailed);
                ok = 1;
            } else if (EventMgr_DeRegisterEvent(s->eventMgr, str_evDiscRemote, s->evDest) != 0
                       || EventMgr_DeRegisterEvent(s->eventMgr, str_evError, s->evDest) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_deRegFailed);
                ok = 1;
            }
            internStarRec_PAL_free(s->evDest);
            s->evDest = 0;
            internStarRec_PAL_free(s->f38);
            s->f38 = 0;
            internStarRec_PAL_free(s->f34);
            s->f34 = 0;
            internStarRec_PAL_free(s->f30);
            s->f30 = 0;
            internStarRec_PAL_free(s->f2c);
            s->f2c = 0;
            internStarRec_PAL_free(s->f3c);
            s->f3c = 0;
            internStarRec_PAL_free(s->f40);
            s->f40 = 0;
            internStarRec_PAL_free(s->f44);
            s->f44 = 0;
            internStarRec_PAL_free((void *)s->dstAddr);
            s->dstAddr = 0;
            s->simState = 0;
            s->f24 = 0;
            s->f28 = 0;
            s->f5c = 0;
            s->f6fc = 0;
            s->state = 0;
        }
        if (ok == 0) {
            if (sSimService_SendGCFResp(s, resp, id_result, result) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_sendRespFailed);
                GCFStruct_FreeGCFStruct(resp);
                ok = 1;
            }
        } else if (resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ok;
}
