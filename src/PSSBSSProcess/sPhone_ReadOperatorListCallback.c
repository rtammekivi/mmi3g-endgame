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
int sPhone_SendReadOperatorListResp(struct sPhone *p, void *gcf, int count, void *stateList, void *codeList,
                                    void *nameList, void *shortNameList, const char *reason,
                                    const char *result) __asm__("FUN_081264a4");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_ReadOperatorListCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081265c4");

extern const char msg_olInvalid[] __asm__("s_0831e6cc");
extern const char msg_olType[] __asm__("s_0831e700");
extern const char msg_olRespHeader[] __asm__("s_0831e73c");
extern const char str_maxCount[] __asm__("s_0831e2d4");
extern const char msg_olGetString[] __asm__("s_0831e784");
extern const char msg_olNotOpen[] __asm__("s_0831e7d0");
extern const char msg_olPaused[] __asm__("s_0831e808");
extern const char msg_olCalloc[] __asm__("s_0831e83c");
extern const char msg_olRespAdd[] __asm__("s_0831e87c");
extern const char msg_olExecute[] __asm__("s_0831e8bc");
extern const char str_stateList[] __asm__("s_0831e8f8");
extern const char str_codeList[] __asm__("s_0831e904");
extern const char str_nameList[] __asm__("s_0831e910");
extern const char str_shortNameList[] __asm__("s_0831e91c");
extern const char res_reasonUnknown[] __asm__("s_08319278");
extern const char msg_olInitList[] __asm__("s_0831e92c");
extern const char msg_olResp[] __asm__("s_0831e970");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char res_paramError[] __asm__("s_08319054");

int sPhone_ReadOperatorListCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    struct GcfS *resp = 0;
    int *maxCount = 0;
    int respId = 0;
    void *stateList = 0;
    void *codeList = 0;
    void *nameList = 0;
    void *shortNameList = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_olInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_olType);
            err = 1;
        } else {
            cmd.type = 36;
            cmd.u.count = 0;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_olRespHeader);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, str_maxCount, &maxCount) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_olGetString);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_olNotOpen);
{ register int k __asm__ ("r10"); __asm__ ("" : "=r" (k)); __asm__ ("" : "+r" (err) : "r" (k)); }
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_olPaused);
                result = res_notAllowed;
            } else if ((cmd.u.list = internStarRec_PAL_calloc(*maxCount, 48)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_olCalloc);
                err = 1;
            } else {
                cmd.max.p = (void *)(unsigned int)(unsigned short)*maxCount;
                if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_olRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_olExecute);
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
                if (GCFStruct_InitListFV(&stateList, str_stateList) != 0
                    || GCFStruct_InitListFV(&codeList, str_codeList) != 0
                    || GCFStruct_InitListFV(&nameList, str_nameList) != 0
                    || GCFStruct_InitListFV(&shortNameList, str_shortNameList) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_olInitList);
                    err = 1;
                } else if (sPhone_SendReadOperatorListResp(p, resp, 0, stateList, codeList, nameList, shortNameList,
                                                           res_reasonUnknown, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_olResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
