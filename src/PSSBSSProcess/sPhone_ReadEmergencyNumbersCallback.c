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
int sPhone_SendReadEmergencyNumbersResp(struct sPhone *p, void *gcf, int count, void *numbers,
                                        const char *result) __asm__("FUN_0812a5fc");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_ReadEmergencyNumbersCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813b1f4");

extern const char msg_enInvalid[] __asm__("s_08331144");
extern const char msg_enType[] __asm__("s_0833117c");
extern const char msg_enRespHeader[] __asm__("s_083311bc");
extern const char str_maxCount[] __asm__("s_0831e2d4");
extern const char msg_enGetString[] __asm__("s_08331208");
extern const char msg_enNotOpen[] __asm__("s_08331258");
extern const char msg_enPaused[] __asm__("s_08331294");
extern const char msg_enCalloc[] __asm__("s_083312cc");
extern const char msg_enRespAdd[] __asm__("s_08331310");
extern const char msg_enExecute[] __asm__("s_08331354");
extern const char str_numbers[] __asm__("s_08318768");
extern const char msg_enInitList[] __asm__("s_08331394");
extern const char msg_enResp[] __asm__("s_083313dc");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char res_paramError[] __asm__("s_08319054");

int sPhone_ReadEmergencyNumbersCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    struct GcfS *resp = 0;
    int *maxCount = 0;
    int respId = 0;
    void *numbers = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_enInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_enType);
            err = 1;
        } else {
            cmd.type = 86;
            cmd.u.count = 0;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_enRespHeader);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, str_maxCount, &maxCount) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_enGetString);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_enNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_enPaused);
                result = res_notAllowed;
            } else if ((cmd.u.list = internStarRec_PAL_calloc(*maxCount, 7)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_enCalloc);
                err = 1;
            } else {
                cmd.max.p = (void *)(unsigned int)(unsigned short)*maxCount;
                if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_enRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_enExecute);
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
                if (GCFStruct_InitListFV(&numbers, str_numbers) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_enInitList);
                    err = 1;
                } else if (sPhone_SendReadEmergencyNumbersResp(p, resp, 0, numbers, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_enResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
