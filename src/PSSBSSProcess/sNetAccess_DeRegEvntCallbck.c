/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    char pad04[0x10 - 0x04];
    int type;
    void *value;
};

struct NetAccess {
    void *owner;
    char pad4[0x7fc - 4];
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
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char *const sNetAccess_events[] __asm__("d_083a0907+69633");
extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidParam[] __asm__("s_08349e3c");
extern const char msg_badType[] __asm__("s_08349e70");
extern const char msg_respFailed[] __asm__("s_08349ea8");
extern const char str_eventList[] __asm__("s_08349b74");
extern const char msg_getNext[] __asm__("s_08349eec");
extern const char msg_badParamType[] __asm__("s_08349f38");
extern const char msg_count[] __asm__("s_08349f70");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char str_all[] __asm__("d_08348f75+3");
extern const char msg_deregister[] __asm__("s_08349fb8");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_08349ffc");

int sNetAccess_DeRegEvntCallbck(void *h, struct NetAccess_Call *call) __asm__("FUN_0814e548");

int sNetAccess_DeRegEvntCallbck(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    const char *dest = 0;
    const char *result = str_resultOk;
    void *resp = 0;
    struct GcfNode *node = 0;
    int count = 0;
    struct GcfNode *p;
    const char *const *q;
    int rc;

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
                            q++;
                        }
                    } else {
                        rc = EventMgr_DeRegisterEvent(n->eventMgr, p->value, dest);
                        if (rc != 0 && rc != 3 && rc != 4) {
                            err = 1;
                            CDispatcher_SendError2Router(n->owner, msg_deregister);
                        }
                    }
                }
            }
            if (err == 0) {
                if (sNetAccess_SendGCFResp(n, resp, str_result, result) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            } else if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
