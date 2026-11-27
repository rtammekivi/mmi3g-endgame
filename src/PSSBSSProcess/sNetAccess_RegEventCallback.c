/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    char pad04[0x10 - 0x04];
    int type;
    void *value;
};

struct NetAccess_Port {
    int open;
    int owned;
    unsigned char flag;
    char pad9[60 - 9];
};

struct NetAccess {
    void *owner;
    char pad4[0x180 - 4];
    unsigned int status;
    char pad184[0x41c - 0x184];
    struct NetAccess_Port ports[4];
    char pad50c[0x520 - 0x50c];
    int dunPort;
    char pad524[0x7fc - 0x524];
    void *eventMgr;
};

struct NetAccess_Call {
    int type;
    char pad4[8];
    const char **sender;
    char pad10[0x18 - 0x10];
    void *fields;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
const char *sNetAccess_NADStatusToString(const unsigned int *state) __asm__("FUN_0814bc68");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char *const sNetAccess_events[] __asm__("d_083a0907+69633");
extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidParam[] __asm__("s_08349ac4");
extern const char msg_badType[] __asm__("s_08349af8");
extern const char msg_respFailed[] __asm__("s_08349b30");
extern const char str_eventList[] __asm__("s_08349b74");
extern const char msg_getNext[] __asm__("s_08349b80");
extern const char msg_badParamType[] __asm__("s_08349bcc");
extern const char msg_count[] __asm__("s_08349c04");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char str_all[] __asm__("d_08348f75+3");
extern const char msg_deregister[] __asm__("s_08349c4c");
extern const char msg_register[] __asm__("s_08349c90");
extern const char str_evNadStatus[] __asm__("s_08347744");
extern const char str_evModemStatus[] __asm__("s_08349cd0");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_08349cec");
extern const char msg_createEvnt[] __asm__("s_08349d2c");
extern const char str_status[] __asm__("s_08349a2c");
extern const char msg_appendFailed[] __asm__("s_08349d6c");
extern const char msg_sendGCFFailed[] __asm__("s_08349db0");
extern const char str_handle[] __asm__("s_083480c0");
extern const char msg_appendIntFailed[] __asm__("s_08349dfc");

int sNetAccess_RegEventCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814e1dc");

int sNetAccess_RegEventCallback(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    const char *dest = 0;
    const char *result = str_resultOk;
    void *evt = 0;
    void *resp = 0;
    struct GcfNode *node = 0;
    int regNad = 0;
    int regModem = 0;
    int count = 0;
    struct GcfNode *p;
    const char *const *q;
    int rc;
    const char *str;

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
                err = 1;
                CDispatcher_SendError2Router(n->owner, msg_respFailed);
            } else if (GCFStruct_GetNextFV4Name(call->fields, str_eventList, &node) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_getNext);
                result = str_resultParamError;
            } else if (node == 0 || node->type != 5) {
                CDispatcher_SendError2Router(n->owner, msg_badParamType);
                result = str_resultParamError;
            } else if (GCFStruct_CountListElements(node, &count) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_count);
                result = str_resultParamError;
            } else if (count > 0) {
                dest = *call->sender;
                for (p = node->value; p != 0; p = p->next) {
                    if (p->type != 2) {
                        CDispatcher_SendError2Router(n->owner, msg_badParamType);
                        result = str_resultParamError;
                    } else if (StarRec_PAL_strcmp(p->value, str_all) == 0) {
                        q = sNetAccess_events;
                        while (*q != 0 && !err) {
                            rc = EventMgr_DeRegisterEvent(n->eventMgr, *q, dest);
                            if (rc != 0 && rc != 3 && rc != 4) {
                                err = 1;
                                CDispatcher_SendError2Router(n->owner, msg_deregister);
                            }
                            if (EventMgr_RegisterEvent(n->eventMgr, *q, dest) != 0) {
                                err = 1;
                                CDispatcher_SendError2Router(n->owner, msg_register);
                            }
                            q++;
                        }
                        regNad = 1;
                        regModem = 1;
                    } else {
                        rc = EventMgr_DeRegisterEvent(n->eventMgr, p->value, dest);
                        if (rc != 0 && rc != 3 && rc != 4) {
                            err = 1;
                            CDispatcher_SendError2Router(n->owner, msg_deregister);
                        }
                        if (EventMgr_RegisterEvent(n->eventMgr, p->value, dest) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(n->owner, msg_register);
                        }
                        if (StarRec_PAL_strcmp(p->value, str_evNadStatus) == 0)
                            regNad = 1;
                        if (StarRec_PAL_strcmp(p->value, str_evModemStatus) == 0)
                            regModem = 1;
                    }
                }
            }
            if (err == 0) {
                if (sNetAccess_SendGCFResp(n, resp, str_result, result) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                } else {
                    if (regNad == 1) {
                        if (GCFStruct_CreateEvnt(dest, str_evNadStatus, &evt) != 0)
                            CDispatcher_SendError2Router(n->owner, msg_createEvnt);
                        else if (str = sNetAccess_NADStatusToString(&n->status), GCFStruct_AppendIdentFV(evt, str_status, str) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                            err = 1;
                        } else if (CDispatcher_SendGCFStruct2Router(n->owner, evt) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_sendGCFFailed);
                            err = 1;
                        } else
                            evt = 0;
                    }
                    if (regModem == 1) {
                        if (GCFStruct_CreateEvnt(dest, str_evModemStatus, &evt) != 0)
                            CDispatcher_SendError2Router(n->owner, msg_createEvnt);
                        else if (GCFStruct_AppendIntFV(evt, str_handle, n->dunPort) != 0
                                 || GCFStruct_AppendIntFV(evt, str_status, n->ports[n->dunPort - 1].flag) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_appendIntFailed);
                            err = 1;
                        } else if (CDispatcher_SendGCFStruct2Router(n->owner, evt) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_sendGCFFailed);
                            err = 1;
                        } else
                            evt = 0;
                    }
                }
            } else if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
