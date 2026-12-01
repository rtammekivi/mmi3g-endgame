/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    union {
        unsigned short count;
        void *list;
    } u;
    union { void *p; char c; } max;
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
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_SendReadSubscriberNumberListResp(struct sPhone *p, void *gcf, int count, void *numberList,
                                            void *numberTypeList, void *serviceList, const char *result)
    __asm__("FUN_08126134");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_ReadSubscriberNumberListCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08126230");

extern const char msg_rsInvalid[] __asm__("s_0831e204");
extern const char msg_rsType[] __asm__("s_0831e240");
extern const char msg_rsRespHeader[] __asm__("s_0831e284");
extern const char str_maxCount[] __asm__("s_0831e2d4");
extern const char msg_rsGetString[] __asm__("s_0831e2e0");
extern const char msg_rsNotOpen[] __asm__("s_0831e334");
extern const char msg_rsPaused[] __asm__("s_0831e374");
extern const char msg_rsParam[] __asm__("s_0831e3b0");
extern const char msg_rsCalloc[] __asm__("s_0831e3ec");
extern const char msg_rsRespAdd[] __asm__("s_0831e434");
extern const char msg_rsExecute[] __asm__("s_0831e47c");
extern const char str_numberList[] __asm__("s_08318768");
extern const char str_numberTypeList[] __asm__("s_08318774");
extern const char str_serviceList[] __asm__("s_0831e4c0");
extern const char msg_rsInitList[] __asm__("s_0831e4d0");
extern const char msg_rsResp[] __asm__("s_0831e51c");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char res_paramError[] __asm__("s_08319054");

int sPhone_ReadSubscriberNumberListCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    struct GcfS *resp = 0;
    int *maxCount = 0;
    int respId = 0;
    void *numberList = 0;
    void *numberTypeList = 0;
    void *serviceList = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_rsInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_rsType);
            err = 1;
        } else {
            cmd.type = 47;
            cmd.u.count = 0;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rsRespHeader);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, str_maxCount, &maxCount) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rsGetString);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rsNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rsPaused);
                result = res_notAllowed;
            } else if (*maxCount < 0) {
                CDispatcher_SendError2Router(p->owner, msg_rsParam);
                result = res_paramError;
            } else if ((cmd.u.list = internStarRec_PAL_calloc(*maxCount, 52)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_rsCalloc);
                err = 1;
            } else {
                cmd.max.p = (void *)(unsigned int)(unsigned short)*maxCount;
                if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rsRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rsExecute);
                    ResponseMgr_Remove(p->respMgr, resp);
                    err = 1;
                }
            }
            if (err != 0) {
                if (cmd.u.list != 0) {
                    internStarRec_PAL_free(cmd.u.list);
                    cmd.u.list = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (GCFStruct_InitListFV(&numberList, str_numberList) != 0
                    || GCFStruct_InitListFV(&numberTypeList, str_numberTypeList) != 0
                    || GCFStruct_InitListFV(&serviceList, str_serviceList) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rsInitList);
                    err = 1;
                } else if (sPhone_SendReadSubscriberNumberListResp(p, resp, 0, numberList, numberTypeList,
                                                                   serviceList, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rsResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
