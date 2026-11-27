/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfAddr {
    const char *name;
};

struct GcfNode {
    struct GcfNode *next;
    char pad04[0x10 - 0x04];
    int type;
    void *value;
};

struct GcfMsg {
    int type;
    char pad04[0x0c - 0x04];
    struct GcfAddr *src;
    char pad10[0x18 - 0x10];
    void *fields;
};

struct sSimService {
    void *owner;
    char pad04[0x64];
    int state;
    char pad6c[0x694];
    void *eventMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *list, int *count) __asm__("FUN_080492d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int sSimService_SendGCFResp(struct sSimService *s, void *resp, const char *name, const char *value) __asm__("FUN_08154c9c");

extern const char str_resultOk[] __asm__("s_0834db38");
extern const char msg_invalidParam[] __asm__("s_0834debc");
extern const char msg_invalidType[] __asm__("s_0834def0");
extern const char msg_createFailed[] __asm__("s_0834df28");
extern const char id_eventList[] __asm__("s_0834df6c");
extern const char msg_eventListFailed[] __asm__("s_0834df78");
extern const char msg_paramType[] __asm__("s_0834dfc4");
extern const char msg_countFailed[] __asm__("s_0834dffc");
extern const char str_resultParamError[] __asm__("s_0834dddc");
extern const char str_all[] __asm__("d_0834e041+3");
extern const char *const simServiceEvents[] __asm__("d_083a0907+69821");
extern const char msg_deRegFailed[] __asm__("s_0834e048");
extern const char msg_regFailed[] __asm__("s_0834e08c");
extern const char str_evConnected[] __asm__("s_0834d258");
extern const char id_result[] __asm__("s_0834dc90");
extern const char msg_sendRespFailed[] __asm__("s_0834e0cc");
extern const char msg_createEvntFailed[] __asm__("s_0834e110");
extern const char msg_sendEvntFailed[] __asm__("s_0834e14c");

int sSimService_RegEvntCallback(struct sSimService *handle, struct GcfMsg *msg) __asm__("FUN_08155368");

int sSimService_RegEvntCallback(struct sSimService *handle, struct GcfMsg *msg)
{
    int ok = 0;
    int connected = 0;
    const char *result = str_resultOk;
    void *resp = 0;
    struct GcfNode *list = 0;
    int count;
    void *evt = 0;
    struct GcfNode *node;
    const char *const *ev;
    const char *dest;
    struct sSimService *s;
    int rc;

    count = 0;

    if (handle == 0)
        ok = handle == 0;
    else {
        s = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(s->owner, msg_invalidParam);
            ok = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(s->owner, msg_invalidType);
            ok = 1;
        } else {
            dest = msg->src->name;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_createFailed);
                ok = 1;
            } else if (GCFStruct_GetNextFV4Name(msg->fields, id_eventList, &list) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_eventListFailed);
                result = str_resultParamError;
            } else if (list == 0 || list->type != 5) {
                CDispatcher_SendError2Router(s->owner, msg_paramType);
                result = str_resultParamError;
            } else if (GCFStruct_CountListElements(list, &count) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_countFailed);
                result = str_resultParamError;
            } else if (count > 0) {
                dest = msg->src->name;
                for (node = list->value; node != 0; node = node->next) {
                    if (node->type != 2) {
                        CDispatcher_SendError2Router(s->owner, msg_paramType);
                        result = str_resultParamError;
                    } else if (StarRec_PAL_strcmp(node->value, str_all) == 0) {
                        for (ev = simServiceEvents; *ev != 0 && ok == 0; ev++) {
                            rc = EventMgr_DeRegisterEvent(s->eventMgr, *ev, dest);
                            if (rc != 0 && rc != 3 && rc != 4) {
                                ok = 1;
                                CDispatcher_SendError2Router(s->owner, msg_deRegFailed);
                            }
                            if (EventMgr_RegisterEvent(s->eventMgr, *ev, dest) != 0) {
                                ok = 1;
                                CDispatcher_SendError2Router(s->owner, msg_regFailed);
                            }
                        }
                        connected = 1;
                    } else {
                        rc = EventMgr_DeRegisterEvent(s->eventMgr, node->value, dest);
                        if (rc != 0 && rc != 3 && rc != 4) {
                            ok = 1;
                            CDispatcher_SendError2Router(s->owner, msg_deRegFailed);
                        }
                        if (EventMgr_RegisterEvent(s->eventMgr, node->value, dest) != 0) {
                            ok = 1;
                            CDispatcher_SendError2Router(s->owner, msg_regFailed);
                        }
                        if (StarRec_PAL_strcmp(node->value, str_evConnected) == 0)
                            connected = 1;
                    }
                }
            }
            if (ok == 0) {
                if (sSimService_SendGCFResp(s, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(s->owner, msg_sendRespFailed);
                    GCFStruct_FreeGCFStruct(resp);
                    ok = 1;
                } else if (connected == 1 && s->state == 3) {
                    if (GCFStruct_CreateEvnt(dest, str_evConnected, &evt) != 0)
                        CDispatcher_SendError2Router(s->owner, msg_createEvntFailed);
                    else if (CDispatcher_SendGCFStruct2Router(s->owner, evt) != 0)
                        CDispatcher_SendError2Router(s->owner, msg_sendEvntFailed);
                }
            } else if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return ok;
}
