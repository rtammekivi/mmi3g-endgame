/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#define PHONE_EVENTS ((const char *const *)0x083b1600)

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

struct sPhone {
    void *owner;
    char pad04[0xf90 - 0x04];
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
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_RegisterEventsCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813698c");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char id_result[] __asm__("s_08318674");
extern const char id_eventList[] __asm__("s_08321fb8");
extern const char d_0832d733[] __asm__("d_0832d733");
extern const char msg_reInvalid[] __asm__("s_0832d5ac");
extern const char msg_reType[] __asm__("s_0832d5e0");
extern const char msg_reRespHeader[] __asm__("s_0832d618");
extern const char msg_reEventList[] __asm__("s_0832d660");
extern const char msg_reParamType[] __asm__("s_0832d6b0");
extern const char msg_reCount[] __asm__("s_0832d6ec");
extern const char msg_reDeRegister[] __asm__("s_0832d738");
extern const char msg_reRegister[] __asm__("s_0832d77c");
extern const char msg_reResp[] __asm__("s_0832d7c0");

int sPhone_RegisterEventsCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    const char *result = res_ok;
    void *resp = 0;
    struct GcfNode *list = 0;
    int count = 0;
    struct GcfNode *node;
    const char *const *ev;
    const char *dest;
    struct sPhone *p;
    int rc;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_reInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_reType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_reRespHeader);
                err = 1;
            } else if (GCFStruct_GetNextFV4Name(msg->fields, id_eventList, &list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_reEventList);
                result = res_paramError;
            } else if (list == 0 || list->type != 5) {
                CDispatcher_SendError2Router(p->owner, msg_reParamType);
                result = res_paramError;
            } else if (GCFStruct_CountListElements(list, &count) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_reCount);
                err = 1;
            } else if (count > 0) {
                dest = msg->src->name;
                for (node = list->value; node != 0; node = node->next) {
                    if (node->type != 2) {
                        CDispatcher_SendError2Router(p->owner, msg_reParamType);
                        result = res_paramError;
                    } else if (StarRec_PAL_strcmp(node->value, d_0832d733 + 1) == 0) {
                        for (ev = PHONE_EVENTS; *ev != 0 && err == 0; ev++) {
                            rc = EventMgr_DeRegisterEvent(p->eventMgr, *ev, dest);
                            if (rc != 0 && rc != 3 && rc != 4) {
                                err = 1;
                                CDispatcher_SendError2Router(p->owner, msg_reDeRegister);
                            }
                            if (EventMgr_RegisterEvent(p->eventMgr, *ev, dest) != 0) {
                                err = 1;
                                CDispatcher_SendError2Router(p->owner, msg_reRegister);
                            }
                        }
                    } else {
                        rc = EventMgr_DeRegisterEvent(p->eventMgr, node->value, dest);
                        if (rc != 0 && rc != 3 && rc != 4) {
                            err = 1;
                            CDispatcher_SendError2Router(p->owner, msg_reDeRegister);
                        }
                        if (EventMgr_RegisterEvent(p->eventMgr, node->value, dest) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(p->owner, msg_reRegister);
                        }
                    }
                }
            }
            if (err == 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_reResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            } else if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
