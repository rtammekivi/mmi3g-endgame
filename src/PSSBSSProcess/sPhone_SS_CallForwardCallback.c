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

struct sPhoneCFCmd {
    int id;
    int type;
    union {
        struct {
            int action;
            int reason;
            int classes;
            char *number;
            int numberType;
            int time;
        } cf;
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
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetNextFV4Name(struct GcfNode *root, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCFCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SS_CallForwardCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081325a4");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_cfInvalid[] __asm__("s_08329378");
extern const char msg_cfType[] __asm__("s_083293ac");
extern const char msg_cfRespHeader[] __asm__("s_083293e4");
extern const char id_reason[] __asm__("s_08318ea0");
extern const char id_action[] __asm__("s_0831b068");
extern const char msg_cfGetAction[] __asm__("s_0832942c");
extern const char id_number[] __asm__("s_08319010");
extern const char msg_cfGetNumber[] __asm__("s_08329478");
extern const char msg_cfCalloc[] __asm__("s_083294c0");
extern const char id_type[] __asm__("s_0831b018");
extern const char id_class[] __asm__("s_0831b10c");
extern const char msg_cfGetClass[] __asm__("s_08329500");
extern const char msg_cfBadList[] __asm__("s_0832954c");
extern const char id_time[] __asm__("s_0832958c");
extern const char msg_cfGetNumberType[] __asm__("s_08329594");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_cfNotOpen[] __asm__("s_083295e0");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_cfPaused[] __asm__("s_08329614");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char rsn_uncond[] __asm__("s_08329644");
extern const char rsn_busy[] __asm__("s_08329660");
extern const char rsn_noReply[] __asm__("s_08329678");
extern const char rsn_noReach[] __asm__("s_08329694");
extern const char rsn_all[] __asm__("s_083296b0");
extern const char rsn_allCond[] __asm__("s_083296c8");
extern const char msg_cfBadReason[] __asm__("s_083296e4");
extern const char act_deactivate[] __asm__("s_0831b358");
extern const char act_activate[] __asm__("s_0831b340");
extern const char act_query[] __asm__("s_0831b374");
extern const char act_register[] __asm__("s_08329720");
extern const char act_erase[] __asm__("s_08329738");
extern const char msg_cfBadAction[] __asm__("s_08329750");
extern const char cc_voice[] __asm__("s_0831b3bc");
extern const char cc_data[] __asm__("s_0831b3d4");
extern const char cc_fax[] __asm__("s_0831b3ec");
extern const char cc_sms[] __asm__("s_0831b400");
extern const char cc_dataSync[] __asm__("s_0831b414");
extern const char cc_dataAsync[] __asm__("s_0831b438");
extern const char cc_packet[] __asm__("s_0831b45c");
extern const char cc_pad[] __asm__("s_0831b480");
extern const char msg_cfBadClass[] __asm__("s_0832978c");
extern const char msg_cfBadElement[] __asm__("s_083297c4");
extern const char msg_cfRespAdd[] __asm__("s_083297fc");
extern const char msg_cwExecute[] __asm__("s_083292fc");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_cfResp[] __asm__("s_08329838");

int sPhone_SS_CallForwardCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCFCmd cmd;
    const char *result = res_ok;
    int respId = 0;
    int *type = 0;
    int *time = 0;
    void *resp = 0;
    const char *reason = 0;
    const char *action = 0;
    const char *number = 0;
    int rsn = 0;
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
            CDispatcher_SendError2Router(p->owner, msg_cfInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_cfType);
            err = 1;
        } else {
            cmd.type = 67;
            cmd.id = 0;
            cmd.flags = 0;
            cmd.u.cf.action = 2;
            cmd.u.cf.reason = 0;
            cmd.u.cf.classes = 7;
            cmd.u.cf.number = 0;
            cmd.u.cf.numberType = 0;
            cmd.u.cf.time = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cfRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_reason, &reason) != 0
                       || GCFStruct_GetIdentifier(msg, id_action, &action) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cfGetAction);
                result = res_paramError;
            } else if (GCFStruct_GetString(msg, id_number, &number) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cfGetNumber);
                result = res_paramError;
            } else if ((cmd.u.cf.number = internStarRec_PAL_calloc(StarRec_PAL_strlen(number) + 1, 1)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_cfCalloc);
                err = 1;
            } else if (StarRec_PAL_strcpy(cmd.u.cf.number, number) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_cfCalloc);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, id_type, &type) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cfGetNumberType);
                result = res_paramError;
            } else if (GCFStruct_GetNextFV4Name(msg->fields, id_class, &classes) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cfGetClass);
                result = res_paramError;
            } else if (classes == 0 || classes->type != 5) {
                CDispatcher_SendError2Router(p->owner, msg_cfBadList);
                result = res_paramError;
            } else if (GCFStruct_GetInteger(msg, id_time, &time) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cfGetNumberType);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cfNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_cfPaused);
                result = res_notAllowed;
            } else {
                if (StarRec_PAL_strcmp(reason, rsn_uncond) == 0)
                    rsn = 0;
                else if (StarRec_PAL_strcmp(reason, rsn_busy) == 0)
                    rsn = 1;
                else if (StarRec_PAL_strcmp(reason, rsn_noReply) == 0)
                    rsn = 2;
                else if (StarRec_PAL_strcmp(reason, rsn_noReach) == 0)
                    rsn = 3;
                else if (StarRec_PAL_strcmp(reason, rsn_all) == 0)
                    rsn = 4;
                else if (StarRec_PAL_strcmp(reason, rsn_allCond) == 0)
                    rsn = 5;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_cfBadReason);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(action, act_deactivate) == 0)
                    act = 0;
                else if (StarRec_PAL_strcmp(action, act_activate) == 0)
                    act = 1;
                else if (StarRec_PAL_strcmp(action, act_query) == 0)
                    act = 2;
                else if (StarRec_PAL_strcmp(action, act_register) == 0)
                    act = 3;
                else if (StarRec_PAL_strcmp(action, act_erase) == 0)
                    act = 4;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_cfBadAction);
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
                                CDispatcher_SendError2Router(p->owner, msg_cfBadClass);
                                result = res_paramError;
                            }
                            n = n->next;
                        } else {
                            CDispatcher_SendError2Router(p->owner, msg_cfBadElement);
                            result = res_paramError;
                        }
                        if (StarRec_PAL_strcmp(result, res_ok) != 0)
                            n = 0;
                    }
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    if ((rsn == 4 || rsn == 5) && act == 2)
                        result = res_paramError;
                    if (number == 0)
                        result = res_paramError;
                    if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                        cmd.u.cf.reason = rsn;
                        cmd.u.cf.action = act;
                        cmd.u.cf.classes = mask;
                        cmd.u.cf.numberType = *type;
                        cmd.u.cf.time = *time;
                        if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_cfRespAdd);
                            err = 1;
                        } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_cwExecute);
                            ResponseMgr_Remove(p->respMgr, resp);
                            err = 1;
                        }
                    }
                }
            }
            if (err != 0) {
                if (cmd.u.cf.number != 0)
                    internStarRec_PAL_free(cmd.u.cf.number);
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_cfResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
