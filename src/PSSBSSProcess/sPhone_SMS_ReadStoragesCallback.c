/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    int arg;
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
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int sPhone_SendReadStoragesResp(struct sPhone *p, void *gcf, void *rdList, void *wrList, void *rxList,
                                const char *result) __asm__("FUN_08126ba0");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SMS_ReadStoragesCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08126c84");

extern const char msg_Invalid[] __asm__("s_0831ef34");
extern const char msg_Type[] __asm__("s_0831ef68");
extern const char msg_RespHeader[] __asm__("s_0831efa4");
extern const char msg_NotOpen[] __asm__("s_0831efec");
extern const char msg_Paused[] __asm__("s_0831f024");
extern const char msg_RespAdd[] __asm__("s_0831f058");
extern const char msg_Execute[] __asm__("s_0831f098");
extern const char id_rd[] __asm__("s_0831f0d4");
extern const char msg_List[] __asm__("s_0831f0e4");
extern const char id_wr[] __asm__("s_0831f128");
extern const char id_rx[] __asm__("s_0831f138");
extern const char msg_Resp[] __asm__("s_0831f148");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");

int sPhone_SMS_ReadStoragesCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    struct GcfS *resp = 0;
    int respId = 0;
    void *rd = 0;
    void *wr = 0;
    void *rx = 0;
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
            cmd.type = 58;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_RespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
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
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (GCFStruct_InitListFV(&rd, id_rd) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_List);
                } else if (GCFStruct_InitListFV(&wr, id_wr) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_List);
                    err = 1;
                } else if (GCFStruct_InitListFV(&rx, id_rx) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_List);
                    err = 1;
                } else if (sPhone_SendReadStoragesResp(p, resp, rd, wr, rx, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_Resp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
