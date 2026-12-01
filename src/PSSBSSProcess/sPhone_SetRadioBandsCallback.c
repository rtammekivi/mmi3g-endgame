/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    char pad04[0x10 - 0x04];
    int type;
    void *value;
};

struct GcfMsg {
    int type;
    char pad04[0x18 - 0x04];
    void *fields;
};

struct sPhoneCmd {
    int id;
    int type;
    int bands;
    char pad0c[0x48 - 0x0c];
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
struct GcfS; int GCFStruct_CreateRespHeader(void *req, struct GcfS **resp) __asm__("FUN_080489a0");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *list, long *count) __asm__("FUN_080492d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SetRadioBandsCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813b5b4");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char id_result[] __asm__("s_08318674");
extern const char id_bands[] __asm__("s_0832294c");
extern const char band_a[] __asm__("s_083229f8");
extern const char band_b[] __asm__("s_08322994");
extern const char band_c[] __asm__("s_08322a14");
extern const char band_d[] __asm__("s_08322a30");
extern const char band_all[] __asm__("s_08331788");
extern const char msg_Invalid[] __asm__("s_0833160c");
extern const char msg_Type[] __asm__("s_08331640");
extern const char msg_RespHeader[] __asm__("s_08331678");
extern const char msg_GetList[] __asm__("s_083316c0");
extern const char msg_ParamType[] __asm__("s_08331708");
extern const char msg_Count[] __asm__("s_08331740");
extern const char msg_Band[] __asm__("s_083317a4");
extern const char msg_Empty[] __asm__("s_083317d4");
extern const char msg_NotOpen[] __asm__("s_08331808");
extern const char msg_Paused[] __asm__("s_0833183c");
extern const char msg_RespAdd[] __asm__("s_0833186c");
extern const char msg_Execute[] __asm__("s_083318a8");
extern const char msg_Resp[] __asm__("s_08331108");

int sPhone_SetRadioBandsCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    struct GcfS *resp = 0;
    int respId = 0;
    struct GcfNode *list = 0;
    long count = 0;
    struct sPhone *p;
    struct GcfNode *node;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_Invalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_Type);
            err = 1;
        } else {
            cmd.type = 73;
            cmd.id = 0;
            cmd.bands = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_RespHeader);
                err = 1;
            } else if (GCFStruct_GetNextFV4Name(msg->fields, id_bands, &list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_GetList);
                result = res_paramError;
            } else if (list == 0 || list->type != 5) {
                CDispatcher_SendError2Router(p->owner, msg_ParamType);
                result = res_paramError;
            } else if (GCFStruct_CountListElements(list, &count) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_Count);
                err = 1;
            } else if (count > 0) {
                for (node = list->value; node != 0; node = node->next) {
                    if (node->type != 1) {
                        CDispatcher_SendError2Router(p->owner, msg_ParamType);
                        result = res_paramError;
                    } else if (StarRec_PAL_strcmp(node->value, band_a) == 0)
                        cmd.bands |= 8;
                    else if (StarRec_PAL_strcmp(node->value, band_b) == 0)
                        cmd.bands |= 1;
                    else if (StarRec_PAL_strcmp(node->value, band_c) == 0)
                        cmd.bands |= 2;
                    else if (StarRec_PAL_strcmp(node->value, band_d) == 0)
                        cmd.bands |= 4;
                    else if (StarRec_PAL_strcmp(node->value, band_all) == 0)
                        cmd.bands |= 15;
                    else {
                        CDispatcher_SendError2Router(p->owner, msg_Band);
                        result = res_paramError;
                    }
                }
            } else {
                CDispatcher_SendError2Router(p->owner, msg_Empty);
                result = res_paramError;
            }
            if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                if (p->notOpen != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_NotOpen);
                    result = res_notOpen;
                } else if (p->paused != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_Paused);
                    result = res_notAllowed;
                } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_RespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_Execute);
                    ResponseMgr_Remove(p->respMgr, resp);
                    err = 1;
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_Resp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
