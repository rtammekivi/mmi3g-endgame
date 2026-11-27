/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneSimAPStopCmd {
    int id;
    int type;
    union {
        struct {
            int devId;
            int discType;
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
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendSimAPResp(struct sPhone *p, void *gcf, const char *simapResult, const char *result) __asm__("FUN_08129030");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneSimAPStopCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SimAPStopCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08132de4");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_spInvalid[] __asm__("s_08329bd8");
extern const char msg_spType[] __asm__("s_08329c08");
extern const char msg_spRespHeader[] __asm__("s_08329c3c");
extern const char id_param[] __asm__("s_08329920");
extern const char msg_spGetParam[] __asm__("s_08329c80");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_spNotOpen[] __asm__("s_08329cc4");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_spPaused[] __asm__("s_08329cf4");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char key_devId[] __asm__("s_083299cc");
extern const char msg_spDevId[] __asm__("s_08329d20");
extern const char key_discType[] __asm__("s_08329d58");
extern const char msg_spDiscType[] __asm__("s_08329d64");
extern const char msg_spRespAdd[] __asm__("s_08329da0");
extern const char msg_spExecute[] __asm__("s_08329dd8");
extern const char simap_errUnspecified[] __asm__("s_08324318");
extern const char msg_spResp[] __asm__("s_08329e10");

int sPhone_SimAPStopCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneSimAPStopCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    const char *param = 0;
    int respId = 0;
    struct sPhone *p;
    char *s;
    int i;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_spInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_spType);
            err = 1;
        } else {
            cmd.type = 23;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_spRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, id_param, &param) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_spGetParam);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_spNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_spPaused);
                result = res_notAllowed;
            } else {
                s = StarRec_PAL_strstr(param, key_devId);
                if (s != 0) {
                    i = 7;
                    cmd.u.p.devId = s[i] - '0';
                    for (i++; s[i] >= '0' && s[i] <= '9'; i++) {
                        cmd.u.p.devId *= 10;
                        cmd.u.p.devId += s[i] - '0';
                    }
                } else {
                    cmd.u.p.devId = 0;
                    CDispatcher_SendError2Router(p->owner, msg_spDevId);
                    result = res_paramError;
                }
                s = StarRec_PAL_strstr(param, key_discType);
                if (s != 0)
                    cmd.u.p.discType = s[10] - '0';
                else {
                    cmd.u.p.discType = 0;
                    CDispatcher_SendError2Router(p->owner, msg_spDiscType);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_spRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_spExecute);
                        ResponseMgr_Remove(p->respMgr, resp);
                        err = 1;
                    }
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendSimAPResp(p, resp, simap_errUnspecified, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_spResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
