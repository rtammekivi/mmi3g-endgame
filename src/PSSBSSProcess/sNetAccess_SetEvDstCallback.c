/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess {
    void *owner;
    char pad4[0x180 - 4];
    unsigned int status;
    char pad184[0x3d0 - 0x184];
    char *evDest;
    char pad3d4[0x7fc - 0x3d4];
    void *eventMgr;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
const char *sNetAccess_NADStatusToString(const unsigned int *state) __asm__("FUN_0814bc68");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char *const sNetAccess_events[] __asm__("d_083a0907+69633");
extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidParam[] __asm__("s_08349830");
extern const char msg_badType[] __asm__("s_08349864");
extern const char msg_respFailed[] __asm__("s_0834989c");
extern const char str_destination[] __asm__("s_083498e0");
extern const char msg_getString[] __asm__("s_083498ec");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char msg_callocFailed[] __asm__("s_08349934");
extern const char msg_strcpyFailed[] __asm__("s_08349970");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_083499ac");
extern const char str_evNadStatus[] __asm__("s_08347744");
extern const char msg_createEvnt[] __asm__("s_083499ec");
extern const char str_status[] __asm__("s_08349a2c");
extern const char msg_appendFailed[] __asm__("s_08349a34");
extern const char msg_sendGCFFailed[] __asm__("s_08349a78");

int sNetAccess_SetEvDstCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814df3c");

int sNetAccess_SetEvDstCallback(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    const char *result = str_resultOk;
    void *resp;
    const char *dest = 0;
    void *evt = 0;
    const char *const *p;
    int rc;
    char *name;
    const char *str;

    resp = 0;
    if (h == 0)
        err = !h;
    else {
        n = h;
        if (call == 0) {
            CDispatcher_SendError2Router(n->owner, msg_invalidParam);
            err = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(n->owner, msg_badType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_respFailed);
                err = 1;
            } else if (GCFStruct_GetString(call, str_destination, &dest) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_getString);
                result = str_resultParamError;
            } else {
                if (n->evDest != 0) {
                    p = sNetAccess_events;
                    while (*p != 0 && !err) {
                        rc = EventMgr_DeRegisterEvent(n->eventMgr, *p, n->evDest);
                        if (rc != 0 && rc != 3 && rc != 4) {
                            err = 1;
                            CDispatcher_SendError2Router(n->owner, msg_callocFailed);
                        }
                        p++;
                    }
                }
                if (*dest != 0) {
                    p = sNetAccess_events;
                    while (*p != 0 && !err) {
                        if (EventMgr_RegisterEvent(n->eventMgr, *p, dest) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(n->owner, msg_callocFailed);
                        }
                        p++;
                    }
                }
                internStarRec_PAL_free(n->evDest);
                n->evDest = 0;
                if (*dest != 0) {
                    name = internStarRec_PAL_calloc(StarRec_PAL_strlen(dest) + 1, 1);
                    n->evDest = name;
                    if (name == 0) {
                        CDispatcher_SendError2Router(n->owner, msg_callocFailed);
                        err = 1;
                    } else if (StarRec_PAL_strcpy(name, dest) == 0) {
                        CDispatcher_SendError2Router(n->owner, msg_strcpyFailed);
                        err = 1;
                    }
                }
            }
            if (err == 0) {
                if (sNetAccess_SendGCFResp(n, resp, str_result, result) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                    GCFStruct_FreeGCFStruct(resp);
                    internStarRec_PAL_free(n->evDest);
                    n->evDest = 0;
                    err = 1;
                } else if (GCFStruct_CreateEvnt(n->evDest, str_evNadStatus, &evt) != 0)
                    CDispatcher_SendError2Router(n->owner, msg_createEvnt);
                else if (str = sNetAccess_NADStatusToString(&n->status), GCFStruct_AppendIdentFV(evt, str_status, str) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                    err = 1;
                } else if (CDispatcher_SendGCFStruct2Router(n->owner, evt) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendGCFFailed);
                    err = 1;
                } else
                    evt = 0;
            } else {
                if (n->evDest != 0) {
                    internStarRec_PAL_free(n->evDest);
                    n->evDest = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    return err;
}
