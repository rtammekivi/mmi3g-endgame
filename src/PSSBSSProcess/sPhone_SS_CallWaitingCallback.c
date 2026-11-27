/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    int pad4[3];
    int type;
    void *value;
};

struct GcfMsg {
    int type;
    int pad4[5];
    struct GcfNode *fields;
};

struct sPhoneSSCmd {
    int id;
    int type;
    union {
        struct {
            int action;
            int classes;
        } p;
        char *str[16];
    } u;
    int flags;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe0 - 0x10];
    int notOpen;
    char pade4[0xc54 - 0xe4];
    void *respMgr;
    char padc58[0x1018 - 0xc58];
    int paused;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int GCFStruct_GetNextFV4Name(struct GcfNode *root, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneSSCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SS_CallWaitingCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08132254");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_cwInvalid[] __asm__("s_08329024");
extern const char msg_cwType[] __asm__("s_08329058");
extern const char msg_cwRespHeader[] __asm__("s_08329090");
extern const char id_action[] __asm__("s_0831b068");
extern const char msg_cwGetAction[] __asm__("s_083290d8");
extern const char id_class[] __asm__("s_0831b10c");
extern const char msg_cwGetClass[] __asm__("s_08329124");
extern const char msg_cwBadList[] __asm__("s_08329170");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_cwNotOpen[] __asm__("s_083291b0");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_cwPaused[] __asm__("s_083291e4");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char act_activate[] __asm__("s_0831b340");
extern const char act_deactivate[] __asm__("s_0831b358");
extern const char act_query[] __asm__("s_0831b374");
extern const char msg_cwBadAction[] __asm__("s_08329214");
extern const char cc_voice[] __asm__("s_0831b3bc");
extern const char cc_data[] __asm__("s_0831b3d4");
extern const char cc_fax[] __asm__("s_0831b3ec");
extern const char cc_sms[] __asm__("s_0831b400");
extern const char cc_dataSync[] __asm__("s_0831b414");
extern const char cc_dataAsync[] __asm__("s_0831b438");
extern const char cc_packet[] __asm__("s_0831b45c");
extern const char cc_pad[] __asm__("s_0831b480");
extern const char msg_cwBadClass[] __asm__("s_08329250");
extern const char msg_cwBadElement[] __asm__("s_08329288");
extern const char msg_cwRespAdd[] __asm__("s_083292c0");
extern const char msg_cwExecute[] __asm__("s_083292fc");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_cwResp[] __asm__("s_08329338");

int sPhone_SS_CallWaitingCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneSSCmd cmd;
    const char *result = res_ok;
    const char *action = 0;
    void *resp = 0;
    int respId = 0;
    int act = 0;
    struct GcfNode *classes = 0;
    int mask = 0;
    struct sPhone *p;
    struct GcfNode *n;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_cwInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_cwType);
            err = 1;
        } else {
            cmd.type = 69;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cwRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_action, &action) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cwGetAction);
                result = res_paramError;
            } else if (GCFStruct_GetNextFV4Name(msg->fields, id_class, &classes) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cwGetClass);
                result = res_paramError;
            } else if (classes == 0 || classes->type != 5) {
                CDispatcher_SendError2Router(p->owner, msg_cwBadList);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cwNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cwPaused);
                result = res_notAllowed;
            } else {
                if (StarRec_PAL_strcmp(action, act_activate) == 0)
                    act = 1;
                else if (StarRec_PAL_strcmp(action, act_deactivate) == 0)
                    act = 0;
                else if (StarRec_PAL_strcmp(action, act_query) == 0)
                    act = 2;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_cwBadAction);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    n = classes->value;
                    while (n != 0) {
                        if (n->type == 1) {
                            if (StarRec_PAL_strcmp(n->value, cc_voice) == 0)
                                mask |= 1;
                            else if (StarRec_PAL_strcmp(n->value, cc_data) == 0)
                                mask |= 2;
                            else if (StarRec_PAL_strcmp(n->value, cc_fax) == 0)
                                mask |= 4;
                            else if (StarRec_PAL_strcmp(n->value, cc_sms) == 0)
                                mask |= 8;
                            else if (StarRec_PAL_strcmp(n->value, cc_dataSync) == 0)
                                mask |= 16;
                            else if (StarRec_PAL_strcmp(n->value, cc_dataAsync) == 0)
                                mask |= 32;
                            else if (StarRec_PAL_strcmp(n->value, cc_packet) == 0)
                                mask |= 64;
                            else if (StarRec_PAL_strcmp(n->value, cc_pad) == 0)
                                mask |= 128;
                            else {
                                CDispatcher_SendError2Router(p->owner, msg_cwBadClass);
                                result = res_paramError;
                            }
                            n = n->next;
                        } else {
                            CDispatcher_SendError2Router(p->owner, msg_cwBadElement);
                            result = res_paramError;
                        }
                        if (StarRec_PAL_strcmp(result, res_ok) != 0)
                            n = 0;
                    }
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    cmd.u.p.action = act;
                    cmd.u.p.classes = mask;
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_cwRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_cwExecute);
                        ResponseMgr_Remove(p->respMgr, resp);
                        err = 1;
                    }
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_cwResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
