/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneSimAPCmd {
    int id;
    int type;
    union {
        struct {
            int devId;
            int sapRole;
            int muxChnl;
            int dataFrmt;
            int beaconPer;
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
int GPhone_Execute(void *phone, struct sPhoneSimAPCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SimAPStartCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08132aec");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_ssInvalid[] __asm__("s_08329878");
extern const char msg_ssType[] __asm__("s_083298a8");
extern const char msg_ssRespHeader[] __asm__("s_083298dc");
extern const char id_param[] __asm__("s_08329920");
extern const char msg_ssGetParam[] __asm__("s_08329928");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_ssNotOpen[] __asm__("s_08329970");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_ssPaused[] __asm__("s_083299a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char key_devId[] __asm__("s_083299cc");
extern const char msg_ssDevId[] __asm__("s_083299d4");
extern const char key_sapRole[] __asm__("s_08329a0c");
extern const char msg_ssSapRole[] __asm__("s_08329a18");
extern const char key_muxChnl[] __asm__("s_08329a54");
extern const char msg_ssMuxChnl[] __asm__("s_08329a60");
extern const char key_dataFrmt[] __asm__("s_08329a9c");
extern const char msg_ssDataFrmt[] __asm__("s_08329aa8");
extern const char key_beaconPer[] __asm__("s_08329ae4");
extern const char msg_ssBeaconPer[] __asm__("s_08329af0");
extern const char msg_ssRespAdd[] __asm__("s_08329b2c");
extern const char msg_ssExecute[] __asm__("s_08329b64");
extern const char simap_errUnspecified[] __asm__("s_08324318");
extern const char msg_ssResp[] __asm__("s_08329b9c");

int sPhone_SimAPStartCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneSimAPCmd cmd;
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
            CDispatcher_SendError2Router(p->owner, msg_ssInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_ssType);
            err = 1;
        } else {
            cmd.type = 22;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ssRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, id_param, &param) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ssGetParam);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ssNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ssPaused);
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
                    CDispatcher_SendError2Router(p->owner, msg_ssDevId);
                    result = res_paramError;
                }
                s = StarRec_PAL_strstr(param, key_sapRole);
                if (s != 0)
                    cmd.u.p.sapRole = s[9] - '0';
                else {
                    cmd.u.p.sapRole = 0;
                    CDispatcher_SendError2Router(p->owner, msg_ssSapRole);
                    result = res_paramError;
                }
                s = StarRec_PAL_strstr(param, key_muxChnl);
                if (s != 0)
                    cmd.u.p.muxChnl = s[9] - '0';
                else {
                    cmd.u.p.muxChnl = 0;
                    CDispatcher_SendError2Router(p->owner, msg_ssMuxChnl);
                    result = res_paramError;
                }
                s = StarRec_PAL_strstr(param, key_dataFrmt);
                if (s != 0)
                    cmd.u.p.dataFrmt = s[10] - '0';
                else {
                    cmd.u.p.dataFrmt = 0;
                    CDispatcher_SendError2Router(p->owner, msg_ssDataFrmt);
                    result = res_paramError;
                }
                s = StarRec_PAL_strstr(param, key_beaconPer);
                if (s != 0)
                    cmd.u.p.beaconPer = s[11] - '0';
                else {
                    cmd.u.p.beaconPer = 0;
                    CDispatcher_SendError2Router(p->owner, msg_ssBeaconPer);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ssRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ssExecute);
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
                    CDispatcher_SendError2Router(p->owner, msg_ssResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
