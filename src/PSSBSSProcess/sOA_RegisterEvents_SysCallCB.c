/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad04[0x0c - 0x04];
    void *eventMgr;
    void *mutex;
    void *core;
    char pad18[0x48 - 0x18];
    int ready;
};

struct GcfCall {
    int type;
    char pad04[0x18 - 0x04];
    void *root;
};

struct GcfResp {
    char pad00[0x10];
    const char **dest;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, struct GcfResp **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetNextFV4Name(void *root, const char *name, void **node) __asm__("FUN_08047660");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_AddGcfFvStringList(void *a, void *list) __asm__("FUN_08048a80");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int ObjectAccess_Common_SysCallResp(struct OA *m, void *resp, const char *name, const char *value) __asm__("FUN_0806b18c");
int ObjectAccessCore_GetStatus(void *db) __asm__("FUN_0807a330");
int sOA_Ready_Event(struct OA *m) __asm__("FUN_0806c1a0");

extern const char str_systemError[] __asm__("s_08270730");
extern const char msg_noCall[] __asm__("s_08271f70");
extern const char msg_badType[] __asm__("s_08271fb4");
extern const char msg_respFailed[] __asm__("s_08271fec");
extern const char key_eventList[] __asm__("s_08272040");
extern const char str_parameterError[] __asm__("s_0827204c");
extern const char msg_getEventList[] __asm__("s_08272068");
extern const char msg_arrayInit[] __asm__("s_082720c4");
extern const char msg_addList[] __asm__("s_08272110");
extern const char msg_badCount[] __asm__("s_08272168");
extern const char msg_numItems[] __asm__("s_082721bc");
extern const char str_all[] __asm__("d_0827220e+2");
extern const char str_evReady[] __asm__("s_08271f20");
extern const char msg_deregister[] __asm__("s_08272214");
extern const char msg_register[] __asm__("s_08272268");
extern const char str_resultOk[] __asm__("s_082708a4");
extern const char msg_mutex[] __asm__("s_082722bc");
extern const char msg_badValue[] __asm__("s_0827230c");
extern const char str_result[] __asm__("s_082708b4");
extern const char msg_sendFailed[] __asm__("s_08272350");

int sOA_RegisterEvents_SysCallCB(struct OA *m, struct GcfCall *call) __asm__("FUN_0806c200");

int sOA_RegisterEvents_SysCallCB(struct OA *m, struct GcfCall *call)
{
    int ret = 0;
    const char *result = str_systemError;
    struct GcfResp *resp = 0;
    void *eventList = 0;
    void *events = 0;
    char *ev = 0;
    unsigned int n = 0;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call->type != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetNextFV4Name(call->root, key_eventList, &eventList) != 0) {
            result = str_parameterError;
            CDispatcher_SendError2Router(m->owner, msg_getEventList);
        } else if (GCFStrArray_Init(&events) != 0)
            CDispatcher_SendError2Router(m->owner, msg_arrayInit);
        else if (GCFStrArray_AddGcfFvStringList(events, eventList) != 0)
            CDispatcher_SendError2Router(m->owner, msg_addList);
        else if (GCFStrArray_GetNumOfItems(events, &n) != 0)
            CDispatcher_SendError2Router(m->owner, msg_numItems);
        else if (n != 1)
            CDispatcher_SendError2Router(m->owner, msg_badCount);
        else if (GCFStrArray_Get(events, 0, &ev) != 0)
            CDispatcher_SendError2Router(m->owner, msg_numItems);
        else if (StarRec_PAL_strcmp(ev, str_all) == 0 || StarRec_PAL_strcmp(ev, str_evReady) == 0) {
            if (StarRec_PAL_MutexWait(m->mutex) != 0)
                CDispatcher_SendError2Router(m->owner, msg_mutex);
            else {
                if (EventMgr_DeRegisterEvent(m->eventMgr, str_evReady, *resp->dest) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_deregister);
                else if (EventMgr_RegisterEvent(m->eventMgr, str_evReady, *resp->dest) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_register);
                else
                    result = str_resultOk;
                if (StarRec_PAL_MutexSignal(m->mutex) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_mutex);
            }
        } else {
            result = str_parameterError;
            CDispatcher_SendError2Router(m->owner, msg_badValue);
        }
        if (ObjectAccess_Common_SysCallResp(m, resp, str_result, result) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
        if (m->ready == 0 && ObjectAccessCore_GetStatus(m->core) == 1)
            sOA_Ready_Event(m);
        if (events != 0)
            GCFStrArray_DeInit(&events);
    }
    return ret;
}
