/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    char *number;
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
    char padc58[0xc88 - 0xc58];
    int phoneType;
    char padc8c[0x1018 - 0xc8c];
    int paused;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendDialResp(void *p, void *gcf, int callId, const char *reason, const char *result) __asm__("FUN_08121cf4");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_MemoryDialCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08122244");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_mdInvalid[] __asm__("s_083192c8");
extern const char msg_mdType[] __asm__("s_083192f8");
extern const char msg_mdRespHeader[] __asm__("s_0831932c");
extern const char id_index[] __asm__("s_08319370");
extern const char msg_mdIndex[] __asm__("s_08319378");
extern const char msg_mdNotOpen[] __asm__("s_083193bc");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_mdPaused[] __asm__("s_083193ec");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_mdRange[] __asm__("s_08319418");
extern const char res_paramError[] __asm__("s_08319054");
extern const char res_notSupported[] __asm__("s_0831944c");
extern const char msg_mdCalloc[] __asm__("s_08319468");
extern const char fmt_memory[] __asm__("s_083194a4");
extern const char msg_mdSprintf[] __asm__("s_083194ac");
extern const char msg_mdRespAdd[] __asm__("s_083194e8");
extern const char msg_mdExecute[] __asm__("s_08319520");
extern const char reason_unknown[] __asm__("s_08319278");
extern const char msg_mdDialResp[] __asm__("s_08319558");

int sPhone_MemoryDialCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int respId = 0;
    int *index = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_mdInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_mdType);
            err = 1;
        } else {
            cmd.type = 10;
            cmd.id = 0;
            cmd.number = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_mdRespHeader);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, id_index, &index) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_mdIndex);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_mdNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_mdPaused);
                result = res_notAllowed;
            } else if ((unsigned int)*index > 999) {
                CDispatcher_SendError2Router(p->owner, msg_mdRange);
                result = res_paramError;
            } else if (p->phoneType != 3)
                result = res_notSupported;
            else {
                cmd.number = internStarRec_PAL_calloc(5, 1);
                if (cmd.number == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_mdCalloc);
                    err = 1;
                } else if (StarRec_PAL_sprintf(cmd.number, fmt_memory, *index) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_mdSprintf);
                    err = 1;
                }
                if (err == 0) {
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_mdRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_mdExecute);
                        ResponseMgr_Remove(p->respMgr, resp);
                        err = 1;
                    }
                }
            }
            if (err != 0) {
                if (cmd.number != 0)
                    internStarRec_PAL_free(cmd.number);
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendDialResp(p, resp, 0, reason_unknown, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_mdDialResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
