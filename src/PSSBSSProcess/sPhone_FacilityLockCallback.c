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

struct sPhoneFacilityCmd {
    int id;
    int type;
    int action;
    int facility;
    char *classes;
    char *password;
    char pad18[0x48 - 0x18];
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
int GPhone_Execute(void *phone, struct sPhoneFacilityCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_FacilityLockCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08123898");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_flInvalid[] __asm__("s_0831af6c");
extern const char msg_flType[] __asm__("s_0831af9c");
extern const char msg_flRespHeader[] __asm__("s_0831afd4");
extern const char id_type[] __asm__("s_0831b018");
extern const char msg_flGetType[] __asm__("s_0831b020");
extern const char id_action[] __asm__("s_0831b068");
extern const char msg_flGetAction[] __asm__("s_0831b070");
extern const char id_password[] __asm__("s_0831b0b8");
extern const char msg_flGetPassword[] __asm__("s_0831b0c4");
extern const char id_class[] __asm__("s_0831b10c");
extern const char msg_flGetClass[] __asm__("s_0831b114");
extern const char msg_flBadList[] __asm__("s_0831b15c");
extern const char msg_flNotOpen[] __asm__("s_0831b198");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_flPaused[] __asm__("s_0831b1cc");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_flCalloc[] __asm__("s_0831b1fc");
extern const char fl_outgoing[] __asm__("s_0831b238");
extern const char fl_outgoingInt[] __asm__("s_0831b254");
extern const char fl_outgoingIntEx[] __asm__("s_0831b274");
extern const char fl_incoming[] __asm__("s_0831b294");
extern const char fl_incomingRoam[] __asm__("s_0831b2b0");
extern const char fl_all[] __asm__("s_0831b2d0");
extern const char fl_allOutgoing[] __asm__("s_0831b2e4");
extern const char fl_allIncoming[] __asm__("s_0831b304");
extern const char fl_pinEntry[] __asm__("s_0831b324");
extern const char act_activate[] __asm__("s_0831b340");
extern const char act_deactivate[] __asm__("s_0831b358");
extern const char act_query[] __asm__("s_0831b374");
extern const char msg_flBadAction[] __asm__("s_0831b38c");
extern const char cc_voice[] __asm__("s_0831b3bc");
extern const char cc_data[] __asm__("s_0831b3d4");
extern const char cc_fax[] __asm__("s_0831b3ec");
extern const char cc_sms[] __asm__("s_0831b400");
extern const char cc_dataSync[] __asm__("s_0831b414");
extern const char cc_dataAsync[] __asm__("s_0831b438");
extern const char cc_packet[] __asm__("s_0831b45c");
extern const char cc_pad[] __asm__("s_0831b480");
extern const char msg_flBadClass[] __asm__("s_0831b4a0");
extern const char msg_flBadElement[] __asm__("s_0831b4d4");
extern const char msg_flStrcpy[] __asm__("s_0831b50c");
extern const char msg_flRespAdd[] __asm__("s_0831b540");
extern const char msg_flExecute[] __asm__("s_0831b57c");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_flResp[] __asm__("s_0831b5b4");

int sPhone_FacilityLockCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneFacilityCmd cmd;
    const char *result = res_ok;
    const char *type = 0;
    const char *action = 0;
    const char *password = 0;
    void *resp = 0;
    int respId = 0;
    struct GcfNode *classes = 0;
    int mask = 0;
    struct sPhone *p;
    struct GcfNode *n;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_flInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_flType);
            err = 1;
        } else {
            cmd.type = 66;
            cmd.id = 0;
            cmd.flags = 0;
            cmd.facility = 9;
            cmd.password = 0;
            cmd.action = 7;
            cmd.classes = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_flRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_type, &type) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_flGetType);
                result = res_paramError;
            } else if (GCFStruct_GetIdentifier(msg, id_action, &action) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_flGetAction);
                result = res_paramError;
            } else if (GCFStruct_GetString(msg, id_password, &password) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_flGetPassword);
                result = res_paramError;
            } else if (GCFStruct_GetNextFV4Name(msg->fields, id_class, &classes) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_flGetClass);
                result = res_paramError;
            } else if (classes == 0 || classes->type != 5) {
                CDispatcher_SendError2Router(p->owner, msg_flBadList);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_flNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_flPaused);
                result = res_notAllowed;
            } else {
                cmd.password = internStarRec_PAL_calloc(StarRec_PAL_strlen(password) + 1, 1);
                if (cmd.password == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_flCalloc);
                    err = 1;
                } else {
                    if (StarRec_PAL_strcmp(type, fl_outgoing) == 0)
                        cmd.facility = 0;
                    else if (StarRec_PAL_strcmp(type, fl_outgoingInt) == 0)
                        cmd.facility = 1;
                    else if (StarRec_PAL_strcmp(type, fl_outgoingIntEx) == 0)
                        cmd.facility = 2;
                    else if (StarRec_PAL_strcmp(type, fl_incoming) == 0)
                        cmd.facility = 3;
                    else if (StarRec_PAL_strcmp(type, fl_incomingRoam) == 0)
                        cmd.facility = 4;
                    else if (StarRec_PAL_strcmp(type, fl_all) == 0)
                        cmd.facility = 5;
                    else if (StarRec_PAL_strcmp(type, fl_allOutgoing) == 0)
                        cmd.facility = 6;
                    else if (StarRec_PAL_strcmp(type, fl_allIncoming) == 0)
                        cmd.facility = 7;
                    else if (StarRec_PAL_strcmp(type, fl_pinEntry) == 0)
                        cmd.facility = 8;
                    if (StarRec_PAL_strcmp(action, act_activate) == 0)
                        cmd.action = 1;
                    else if (StarRec_PAL_strcmp(action, act_deactivate) == 0)
                        cmd.action = 0;
                    else if (StarRec_PAL_strcmp(action, act_query) == 0)
                        cmd.action = 2;
                    else {
                        CDispatcher_SendError2Router(p->owner, msg_flBadAction);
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
                                    CDispatcher_SendError2Router(p->owner, msg_flBadClass);
                                    result = res_paramError;
                                }
                                n = n->next;
                            } else {
                                CDispatcher_SendError2Router(p->owner, msg_flBadElement);
                                result = res_paramError;
                            }
                            if (StarRec_PAL_strcmp(result, res_ok) != 0)
                                n = 0;
                        }
                        cmd.classes = (char *)mask;
                        if (StarRec_PAL_strcpy(cmd.password, password) == 0) {
                            CDispatcher_SendError2Router(p->owner, msg_flStrcpy);
                            err = 1;
                        } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_flRespAdd);
                            err = 1;
                        } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_flExecute);
                            ResponseMgr_Remove(p->respMgr, resp);
                            err = 1;
                        }
                    }
                }
            }
            if (err != 0) {
                if (cmd.password != 0)
                    internStarRec_PAL_free(cmd.password);
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_flResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
