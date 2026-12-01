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
    int types;
    int storage;
    char pad10[0x48 - 0x10];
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
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *list, int *count) __asm__("FUN_080492d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, long *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SMS_DeleteAllCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08139a00");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char id_result[] __asm__("s_08318674");
extern const char id_storage[] __asm__("s_0831f280");
extern const char id_types[] __asm__("s_0832f7ac");
extern const char type_0[] __asm__("s_083208ec");
extern const char type_1[] __asm__("s_08325cf4");
extern const char type_2[] __asm__("s_08325d30");
extern const char type_3[] __asm__("s_08325d14");
extern const char type_4[] __asm__("s_0832f94c");
extern const char storage_0[] __asm__("s_0831f364");
extern const char storage_1[] __asm__("s_0831f37c");
extern const char storage_2[] __asm__("s_0831f394");
extern const char storage_3[] __asm__("s_0831f3ac");
extern const char storage_4[] __asm__("s_0831f3c4");
extern const char storage_5[] __asm__("s_0831f3dc");
extern const char msg_Invalid[] __asm__("s_0832f6f8");
extern const char msg_Type[] __asm__("s_0832f72c");
extern const char msg_RespHeader[] __asm__("s_0832f764");
extern const char msg_Storage[] __asm__("s_0831f288");
extern const char msg_GetList[] __asm__("s_0832f7b8");
extern const char msg_ParamType[] __asm__("s_0832f808");
extern const char msg_NotOpen[] __asm__("s_0832f840");
extern const char msg_Paused[] __asm__("s_0832f874");
extern const char msg_Count[] __asm__("s_0832f8a4");
extern const char msg_Empty[] __asm__("s_0832f8ec");
extern const char msg_UnknownType[] __asm__("s_0832f960");
extern const char msg_UnknownStorage[] __asm__("s_0832f990");
extern const char msg_RespAdd[] __asm__("s_0832f9c8");
extern const char msg_Execute[] __asm__("s_0832fa04");
extern const char msg_Resp[] __asm__("s_0832fa40");

int sPhone_SMS_DeleteAllCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    struct GcfS *resp = 0;
    struct GcfNode *list = 0;
    int count = 0;
    int idx = 0;
    long respId = 0;
    const char *storage = 0;
    struct GcfNode *node;
    struct sPhone *p;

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
            cmd.type = 53;
            cmd.id = 0;
            cmd.types = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_RespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_storage, &storage) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_Storage);
                result = res_paramError;
            } else if (GCFStruct_GetNextFV4Name(msg->fields, id_types, &list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_GetList);
                result = res_paramError;
            } else if (list == 0 || list->type != 5) {
                CDispatcher_SendError2Router(p->owner, msg_ParamType);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_NotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_Paused);
                result = res_notAllowed;
            } else if (GCFStruct_CountListElements(list, &count) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_Count);
                err = 1;
            } else if (count <= 0) {
                CDispatcher_SendError2Router(p->owner, msg_Empty);
                result = res_paramError;
            } else {
                for (node = list->value; node != 0; node = node->next) {
                    if (node->type != 1) {
                        CDispatcher_SendError2Router(p->owner, msg_ParamType);
                        result = res_paramError;
                    } else {
                        if (StarRec_PAL_strcmp(node->value, type_0) == 0)
                            idx = 0;
                        else if (StarRec_PAL_strcmp(node->value, type_1) == 0)
                            idx = 1;
                        else if (StarRec_PAL_strcmp(node->value, type_2) == 0)
                            idx = 2;
                        else if (StarRec_PAL_strcmp(node->value, type_3) == 0)
                            idx = 3;
                        else if (StarRec_PAL_strcmp(node->value, type_4) == 0)
                            idx = 4;
                        else {
                            CDispatcher_SendError2Router(p->owner, msg_UnknownType);
                            result = res_paramError;
                        }
                        cmd.types |= 1 << idx;
                    }
                }
                if (StarRec_PAL_strcmp(storage, storage_0) == 0)
                    cmd.storage = 0;
                else if (StarRec_PAL_strcmp(storage, storage_1) == 0)
                    cmd.storage = 1;
                else if (StarRec_PAL_strcmp(storage, storage_2) == 0)
                    cmd.storage = 2;
                else if (StarRec_PAL_strcmp(storage, storage_3) == 0)
                    cmd.storage = 3;
                else if (StarRec_PAL_strcmp(storage, storage_4) == 0)
                    cmd.storage = 4;
                else if (StarRec_PAL_strcmp(storage, storage_5) == 0)
                    cmd.storage = 5;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_UnknownStorage);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_RespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_Execute);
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
                    CDispatcher_SendError2Router(p->owner, msg_Resp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
